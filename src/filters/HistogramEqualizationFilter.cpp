#include "filters/HistogramEqualizationFilter.h"

#include <opencv2/imgproc.hpp>
#include <stdexcept>

namespace mit {

cv::Mat HistogramEqualizationFilter::apply(const cv::Mat& input) {
    if (input.empty()) {
        throw std::invalid_argument("HistogramEqualizationFilter: input image is empty.");
    }

    cv::Mat gray;
    if (input.channels() == 1) {
        gray = input;
    } else {
        cv::cvtColor(input, gray, cv::COLOR_BGR2GRAY);
    }

    cv::Mat equalized;
    cv::equalizeHist(gray, equalized);
    return equalized;
}

}  // namespace mit
