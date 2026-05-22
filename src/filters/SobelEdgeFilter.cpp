#include "filters/SobelEdgeFilter.h"

#include <opencv2/imgproc.hpp>
#include <stdexcept>

namespace mit {

cv::Mat SobelEdgeFilter::apply(const cv::Mat& input) {
    if (input.empty()) {
        throw std::invalid_argument("SobelEdgeFilter: input image is empty.");
    }

    cv::Mat gray;
    if (input.channels() == 1) {
        gray = input;
    } else {
        cv::cvtColor(input, gray, cv::COLOR_BGR2GRAY);
    }

    cv::Mat gradX;
    cv::Mat gradY;
    cv::Sobel(gray, gradX, CV_16S, 1, 0, 3);
    cv::Sobel(gray, gradY, CV_16S, 0, 1, 3);

    cv::Mat absX;
    cv::Mat absY;
    cv::convertScaleAbs(gradX, absX);
    cv::convertScaleAbs(gradY, absY);

    cv::Mat magnitude;
    cv::addWeighted(absX, 0.5, absY, 0.5, 0.0, magnitude);
    return magnitude;
}

}  // namespace mit
