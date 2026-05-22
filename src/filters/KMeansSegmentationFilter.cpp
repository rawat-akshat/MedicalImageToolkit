#include "filters/KMeansSegmentationFilter.h"

#include <opencv2/core.hpp>
#include <stdexcept>

namespace mit {

KMeansSegmentationFilter::KMeansSegmentationFilter(int clusterCount) : clusterCount_(clusterCount) {
    if (clusterCount_ < 2) {
        clusterCount_ = 2;
    }
    if (clusterCount_ > 10) {
        clusterCount_ = 10;
    }
}

cv::Mat KMeansSegmentationFilter::apply(const cv::Mat& input) {
    if (input.empty()) {
        throw std::invalid_argument("KMeansSegmentationFilter: input image is empty.");
    }

    // Flatten each pixel into a feature vector for clustering in intensity space.
    cv::Mat samples = input.reshape(1, input.rows * input.cols);
    samples.convertTo(samples, CV_32F);

    cv::Mat labels;
    cv::Mat centers;
    const cv::TermCriteria criteria(cv::TermCriteria::EPS + cv::TermCriteria::MAX_ITER, 20, 1.0);
    cv::kmeans(samples, clusterCount_, labels, criteria, 3, cv::KMEANS_PP_CENTERS, centers);

    cv::Mat quantized(samples.rows, samples.cols, CV_32F);
    for (int i = 0; i < samples.rows; ++i) {
        const int clusterIdx = labels.at<int>(i);
        centers.row(clusterIdx).copyTo(quantized.row(i));
    }

    quantized.convertTo(quantized, CV_8U);
    return quantized.reshape(input.channels(), input.rows);
}

std::string KMeansSegmentationFilter::name() const {
    return "K-Means Segmentation (K=" + std::to_string(clusterCount_) + ")";
}

}  // namespace mit
