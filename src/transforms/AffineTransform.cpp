#include "transforms/AffineTransform.h"

#include <opencv2/imgproc.hpp>
#include <stdexcept>

namespace mit {

AffineTransform::AffineTransform()
    // Mild horizontal shear toward the right plus a small translation.
    : matrix_{1.0, 0.3, 0.0, 0.0, 1.0, 0.0} {}

AffineTransform::AffineTransform(const std::array<double, 6>& matrix2x3) : matrix_(matrix2x3) {}

cv::Mat AffineTransform::apply(const cv::Mat& input) {
    if (input.empty()) {
        throw std::invalid_argument("AffineTransform: input image is empty.");
    }

    // Affine maps: [x'] = [a11 a12][x] + [tx]
    //               [y']   [a21 a22][y]   [ty]
    // Packed into OpenCV's 2x3 warp matrix for warpAffine.
    cv::Mat M = (cv::Mat_<double>(2, 3) << matrix_[0], matrix_[1], matrix_[2],
                 matrix_[3], matrix_[4], matrix_[5]);

    cv::Mat output;
    cv::warpAffine(input, output, M, input.size(), cv::INTER_LINEAR, cv::BORDER_CONSTANT,
                   cv::Scalar());
    return output;
}

std::string AffineTransform::name() const {
    return "Affine Transform";
}

}  // namespace mit
