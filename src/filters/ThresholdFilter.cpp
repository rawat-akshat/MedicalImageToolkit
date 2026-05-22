#include "filters/ThresholdFilter.h"

#include <opencv2/imgproc.hpp>
#include <stdexcept>

namespace mit {

ThresholdFilter::ThresholdFilter(double thresholdValue) : thresholdValue_(thresholdValue) {
    if (thresholdValue_ < 0.0) {
        thresholdValue_ = 0.0;
    }
    if (thresholdValue_ > 255.0) {
        thresholdValue_ = 255.0;
    }
}

cv::Mat ThresholdFilter::apply(const cv::Mat& input) {
    if (input.empty()) {
        throw std::invalid_argument("ThresholdFilter: input image is empty.");
    }

    cv::Mat gray;
    if (input.channels() == 1) {
        gray = input;
    } else {
        cv::cvtColor(input, gray, cv::COLOR_BGR2GRAY);
    }

    cv::Mat binary;
    cv::threshold(gray, binary, thresholdValue_, 255.0, cv::THRESH_BINARY);
    return binary;
}

std::string ThresholdFilter::name() const {
    return "Binary Threshold (t=" + std::to_string(static_cast<int>(thresholdValue_)) + ")";
}

}  // namespace mit
