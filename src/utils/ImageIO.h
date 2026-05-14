#pragma once

#include <opencv2/core.hpp>
#include <string>

namespace mit {

/**
 * Thin I/O helpers for common raster formats used in image review workflows.
 */
class ImageIO {
public:
    static bool load(const std::string& path, cv::Mat& out, std::string* error = nullptr);
    static bool save(const std::string& path, const cv::Mat& image, std::string* error = nullptr);
    static bool isSupportedExtension(const std::string& path);
};

}  // namespace mit
