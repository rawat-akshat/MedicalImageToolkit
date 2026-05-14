#include "utils/ImageIO.h"

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <cctype>
#include <filesystem>

namespace mit {
namespace {

std::string toLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return value;
}

std::string extensionOf(const std::string& path) {
    const auto ext = std::filesystem::path(path).extension().string();
    return toLower(ext);
}

}  // namespace

bool ImageIO::isSupportedExtension(const std::string& path) {
    const std::string ext = extensionOf(path);
    return ext == ".jpg" || ext == ".jpeg" || ext == ".png" || ext == ".bmp";
}

bool ImageIO::load(const std::string& path, cv::Mat& out, std::string* error) {
    if (path.empty()) {
        if (error) {
            *error = "File path is empty.";
        }
        return false;
    }

    if (!std::filesystem::exists(path)) {
        if (error) {
            *error = "File does not exist: " + path;
        }
        return false;
    }

    if (!isSupportedExtension(path)) {
        if (error) {
            *error = "Unsupported format. Please use JPG, JPEG, PNG, or BMP.";
        }
        return false;
    }

    // Keep color channels as loaded (BGR for color images).
    out = cv::imread(path, cv::IMREAD_UNCHANGED);
    if (out.empty()) {
        if (error) {
            *error = "Failed to decode image. The file may be corrupted or unreadable.";
        }
        return false;
    }

    // Normalize 16-bit / unusual depths for consistent UI processing.
    if (out.depth() != CV_8U) {
        cv::Mat converted;
        out.convertTo(converted, CV_8U, out.depth() == CV_16U ? 1.0 / 256.0 : 1.0);
        out = converted;
    }

    if (out.channels() == 4) {
        cv::Mat bgr;
        cv::cvtColor(out, bgr, cv::COLOR_BGRA2BGR);
        out = bgr;
    }

    return true;
}

bool ImageIO::save(const std::string& path, const cv::Mat& image, std::string* error) {
    if (image.empty()) {
        if (error) {
            *error = "Cannot save an empty image.";
        }
        return false;
    }

    if (!isSupportedExtension(path)) {
        if (error) {
            *error = "Unsupported save format. Please use JPG, JPEG, PNG, or BMP.";
        }
        return false;
    }

    if (!cv::imwrite(path, image)) {
        if (error) {
            *error = "Failed to write image to: " + path;
        }
        return false;
    }
    return true;
}

}  // namespace mit
