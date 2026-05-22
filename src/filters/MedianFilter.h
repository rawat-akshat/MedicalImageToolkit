#pragma once

#include "filters/ImageFilter.h"

namespace mit {

class MedianFilter : public ImageFilter {
public:
    explicit MedianFilter(int kernelSize = 5);

    cv::Mat apply(const cv::Mat& input) override;
    std::string name() const override;

private:
    int kernelSize_;
};

}  // namespace mit
