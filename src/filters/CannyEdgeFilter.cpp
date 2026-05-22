#include "filters/CannyEdgeFilter.h"

#include <opencv2/imgproc.hpp>
#include <stdexcept>

namespace mit {

CannyEdgeFilter::CannyEdgeFilter(double lowThreshold, double highThreshold)
    : lowThreshold_(lowThreshold), highThreshold_(highThreshold) {
    if (lowThreshold_ < 0.0) {
        lowThreshold_ = 0.0;
    }
    if (highThreshold_ < lowThreshold_) {
        highThreshold_ = lowThreshold_;
    }
}

cv::Mat CannyEdgeFilter::apply(const cv::Mat& input) {
    if (input.empty()) {
        throw std::invalid_argument("CannyEdgeFilter: input image is empty.");
    }

    cv::Mat gray;
    if (input.channels() == 1) {
        gray = input;
    } else {
        cv::cvtColor(input, gray, cv::COLOR_BGR2GRAY);
    }

    cv::Mat edges;
    cv::Canny(gray, edges, lowThreshold_, highThreshold_);
    return edges;
}

std::string CannyEdgeFilter::name() const {
    return "Canny Edges (lo=" + std::to_string(static_cast<int>(lowThreshold_)) +
           ", hi=" + std::to_string(static_cast<int>(highThreshold_)) + ")";
}

}  // namespace mit
