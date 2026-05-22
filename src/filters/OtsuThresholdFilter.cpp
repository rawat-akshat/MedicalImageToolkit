#include "filters/OtsuThresholdFilter.h"

#include <opencv2/imgproc.hpp>
#include <stdexcept>

namespace mit {

cv::Mat OtsuThresholdFilter::apply(const cv::Mat& input) {
    if (input.empty()) {
        throw std::invalid_argument("OtsuThresholdFilter: input image is empty.");
    }

    cv::Mat gray;
    if (input.channels() == 1) {
        gray = input;
    } else {
        cv::cvtColor(input, gray, cv::COLOR_BGR2GRAY);
    }

    cv::Mat binary;
    cv::threshold(gray, binary, 0.0, 255.0, cv::THRESH_BINARY | cv::THRESH_OTSU);
    return binary;
}

}  // namespace mit
