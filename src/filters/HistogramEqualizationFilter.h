#pragma once

#include "filters/ImageFilter.h"

namespace mit {

class HistogramEqualizationFilter : public ImageFilter {
public:
    cv::Mat apply(const cv::Mat& input) override;
    std::string name() const override { return "Histogram Equalization"; }
};

}  // namespace mit
