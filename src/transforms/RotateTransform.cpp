#include "transforms/RotateTransform.h"

#include <opencv2/imgproc.hpp>
#include <cmath>
#include <stdexcept>

namespace mit {

RotateTransform::RotateTransform(double angleDegrees) : angleDegrees_(angleDegrees) {}

cv::Mat RotateTransform::apply(const cv::Mat& input) {
    if (input.empty()) {
        throw std::invalid_argument("RotateTransform: input image is empty.");
    }

    const cv::Point2f center(static_cast<float>(input.cols) / 2.0f,
                             static_cast<float>(input.rows) / 2.0f);

    // Rotation matrix R = [[cos θ, -sin θ], [sin θ, cos θ]] about the image center,
    // packaged by OpenCV as a 2x3 affine matrix that also encodes translation.
    cv::Mat rotation = cv::getRotationMatrix2D(center, angleDegrees_, 1.0);

    // Expand the destination canvas so rotated corners are not clipped.
    const double radians = angleDegrees_ * CV_PI / 180.0;
    const double cosA = std::abs(std::cos(radians));
    const double sinA = std::abs(std::sin(radians));
    const int newWidth = static_cast<int>(std::round(input.rows * sinA + input.cols * cosA));
    const int newHeight = static_cast<int>(std::round(input.rows * cosA + input.cols * sinA));

    rotation.at<double>(0, 2) += (newWidth / 2.0) - center.x;
    rotation.at<double>(1, 2) += (newHeight / 2.0) - center.y;

    cv::Mat output;
    cv::warpAffine(input, output, rotation, cv::Size(newWidth, newHeight),
                   cv::INTER_LINEAR, cv::BORDER_CONSTANT, cv::Scalar());
    return output;
}

std::string RotateTransform::name() const {
    return "Rotate (" + std::to_string(static_cast<int>(angleDegrees_)) + " deg)";
}

}  // namespace mit
