#pragma once

#include "filters/ImageFilter.h"

namespace mit {

class ThresholdFilter : public ImageFilter {
public:
    explicit ThresholdFilter(double thresholdValue = 128.0);

    cv::Mat apply(const cv::Mat& input) override;
    std::string name() const override;

private:
    double thresholdValue_;
};

}  // namespace mit
