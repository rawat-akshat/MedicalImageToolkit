#pragma once

#include "transforms/ImageTransform.h"

namespace mit {

class ScaleTransform : public ImageTransform {
public:
    explicit ScaleTransform(double scaleFactor = 1.0);

    cv::Mat apply(const cv::Mat& input) override;
    std::string name() const override;

private:
    double scaleFactor_;
};

}  // namespace mit
