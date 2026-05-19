#pragma once

#include <opencv2/core.hpp>
#include <string>

namespace mit {

class ImageFilter {
public:
    virtual ~ImageFilter() = default;
    virtual cv::Mat apply(const cv::Mat& input) = 0;
    virtual std::string name() const = 0;
};

}  // namespace mit
