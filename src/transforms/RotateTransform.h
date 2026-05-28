#pragma once

#include "transforms/ImageTransform.h"

namespace mit {

class RotateTransform : public ImageTransform {
public:
    explicit RotateTransform(double angleDegrees = 0.0);

    cv::Mat apply(const cv::Mat& input) override;
    std::string name() const override;

private:
    double angleDegrees_;
};

}  // namespace mit
