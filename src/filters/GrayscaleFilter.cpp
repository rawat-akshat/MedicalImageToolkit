#include "filters/GrayscaleFilter.h"

#include <opencv2/imgproc.hpp>
#include <stdexcept>

namespace mit {

cv::Mat GrayscaleFilter::apply(const cv::Mat& input) {
    if (input.empty()) {
        throw std::invalid_argument("GrayscaleFilter: input image is empty.");
    }
    if (input.channels() == 1) {
        return input.clone();
    }

    cv::Mat gray;
    if (input.channels() == 3) {
        cv::cvtColor(input, gray, cv::COLOR_BGR2GRAY);
    } else if (input.channels() == 4) {
        cv::cvtColor(input, gray, cv::COLOR_BGRA2GRAY);
    } else {
        throw std::invalid_argument("GrayscaleFilter: unsupported channel count.");
    }
    return gray;
}

}  // namespace mit
