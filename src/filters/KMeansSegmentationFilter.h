#pragma once

#include "filters/ImageFilter.h"

namespace mit {

class KMeansSegmentationFilter : public ImageFilter {
public:
    explicit KMeansSegmentationFilter(int clusterCount = 3);

    cv::Mat apply(const cv::Mat& input) override;
    std::string name() const override;

private:
    int clusterCount_;
};

}  // namespace mit
