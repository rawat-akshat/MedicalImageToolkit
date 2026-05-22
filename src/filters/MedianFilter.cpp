#include "filters/MedianFilter.h"

#include <opencv2/imgproc.hpp>
#include <stdexcept>

namespace mit {

MedianFilter::MedianFilter(int kernelSize) : kernelSize_(kernelSize) {
    if (kernelSize_ < 3) {
        kernelSize_ = 3;
    }
    if (kernelSize_ % 2 == 0) {
        ++kernelSize_;
    }
}

cv::Mat MedianFilter::apply(const cv::Mat& input) {
    if (input.empty()) {
        throw std::invalid_argument("MedianFilter: input image is empty.");
    }
    cv::Mat output;
    cv::medianBlur(input, output, kernelSize_);
    return output;
}

std::string MedianFilter::name() const {
    return "Median Filter (k=" + std::to_string(kernelSize_) + ")";
}

}  // namespace mit
