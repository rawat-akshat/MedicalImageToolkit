#include "filters/GaussianBlurFilter.h"

#include <opencv2/imgproc.hpp>
#include <stdexcept>

namespace mit {

GaussianBlurFilter::GaussianBlurFilter(int kernelSize) : kernelSize_(kernelSize) {
    if (kernelSize_ < 1) {
        kernelSize_ = 1;
    }
    if (kernelSize_ % 2 == 0) {
        ++kernelSize_;
    }
}

cv::Mat GaussianBlurFilter::apply(const cv::Mat& input) {
    if (input.empty()) {
        throw std::invalid_argument("GaussianBlurFilter: input image is empty.");
    }
    cv::Mat output;
    cv::GaussianBlur(input, output, cv::Size(kernelSize_, kernelSize_), 0.0);
    return output;
}

std::string GaussianBlurFilter::name() const {
    return "Gaussian Blur (k=" + std::to_string(kernelSize_) + ")";
}

}  // namespace mit
