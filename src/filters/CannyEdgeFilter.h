#pragma once

#include "filters/ImageFilter.h"

namespace mit {

class CannyEdgeFilter : public ImageFilter {
public:
    CannyEdgeFilter(double lowThreshold = 50.0, double highThreshold = 150.0);

    cv::Mat apply(const cv::Mat& input) override;
    std::string name() const override;

private:
    double lowThreshold_;
    double highThreshold_;
};

}  // namespace mit
