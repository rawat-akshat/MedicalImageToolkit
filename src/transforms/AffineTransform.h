#pragma once

#include "transforms/ImageTransform.h"

#include <array>

namespace mit {

/**
 * Applies a general 2D affine transform given as a 2x3 matrix
 * [[a11, a12, tx], [a21, a22, ty]].
 */
class AffineTransform : public ImageTransform {
public:
    /// Defaults to a mild shear + translation useful as a demo preset.
    AffineTransform();
    explicit AffineTransform(const std::array<double, 6>& matrix2x3);

    cv::Mat apply(const cv::Mat& input) override;
    std::string name() const override;

private:
    std::array<double, 6> matrix_;
};

}  // namespace mit
