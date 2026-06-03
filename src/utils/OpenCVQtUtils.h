#pragma once

#include <QImage>
#include <opencv2/core.hpp>

namespace mit {

/**
 * Converts between OpenCV mats and Qt images for display / optional round-trips.
 */
class OpenCVQtUtils {
public:
    static QImage matToQImage(const cv::Mat& mat);
    static cv::Mat qImageToMat(const QImage& image);
};

}  // namespace mit
