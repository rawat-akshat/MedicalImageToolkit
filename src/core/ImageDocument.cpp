#include "core/ImageDocument.h"

#include "utils/ImageIO.h"

namespace mit {

bool ImageDocument::load(const std::string& path, std::string* error) {
    cv::Mat image;
    if (!ImageIO::load(path, image, error)) {
        return false;
    }

    original_ = image;
    current_ = image.clone();
    filePath_ = path;
    return true;
}

bool ImageDocument::save(const std::string& path, std::string* error) const {
    if (current_.empty()) {
        if (error) {
            *error = "No processed image available to save.";
        }
        return false;
    }
    return ImageIO::save(path, current_, error);
}

void ImageDocument::reset() {
    if (!original_.empty()) {
        current_ = original_.clone();
    }
}

bool ImageDocument::isEmpty() const {
    return original_.empty() || current_.empty();
}

void ImageDocument::setCurrent(const cv::Mat& image) {
    current_ = image.clone();
}

ImageMetadata ImageDocument::metadata() const {
    ImageMetadata meta;
    meta.filePath = filePath_;
    if (!current_.empty()) {
        meta.width = current_.cols;
        meta.height = current_.rows;
        meta.channels = current_.channels();
    }
    return meta;
}

}  // namespace mit
