#include "transforms/ScaleTransform.h"

#include <opencv2/imgproc.hpp>
#include <stdexcept>

namespace mit {

ScaleTransform::ScaleTransform(double scaleFactor) : scaleFactor_(scaleFactor) {
    if (scaleFactor_ <= 0.0) {
        scaleFactor_ = 1.0;
    }
}

cv::Mat ScaleTransform::apply(const cv::Mat& input) {
    if (input.empty()) {
        throw std::invalid_argument("ScaleTransform: input image is empty.");
    }

    cv::Mat output;
    cv::resize(input, output, cv::Size(), scaleFactor_, scaleFactor_,
               scaleFactor_ < 1.0 ? cv::INTER_AREA : cv::INTER_LINEAR);
    return output;
}

std::string ScaleTransform::name() const {
    return "Scale (x" + std::to_string(scaleFactor_) + ")";
}

}  // namespace mit
