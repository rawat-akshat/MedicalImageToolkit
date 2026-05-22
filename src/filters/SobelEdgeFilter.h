#pragma once

#include "filters/ImageFilter.h"

namespace mit {

class SobelEdgeFilter : public ImageFilter {
public:
    cv::Mat apply(const cv::Mat& input) override;
    std::string name() const override { return "Sobel Edges"; }
};

}  // namespace mit
