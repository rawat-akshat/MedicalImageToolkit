#pragma once

#include "filters/ImageFilter.h"

namespace mit {

class GaussianBlurFilter : public ImageFilter {
public:
    explicit GaussianBlurFilter(int kernelSize = 5);

    cv::Mat apply(const cv::Mat& input) override;
    std::string name() const override;

private:
    int kernelSize_;
};

}  // namespace mit
