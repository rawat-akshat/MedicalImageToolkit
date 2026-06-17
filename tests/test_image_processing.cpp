#include "core/ImageDocument.h"
#include "core/ImageProcessor.h"
#include "core/OperationHistory.h"
#include "filters/CannyEdgeFilter.h"
#include "filters/GrayscaleFilter.h"
#include "filters/KMeansSegmentationFilter.h"
#include "filters/OtsuThresholdFilter.h"
#include "transforms/RotateTransform.h"
#include "utils/ImageIO.h"

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

#ifndef TEST_DATA_DIR
#define TEST_DATA_DIR "tests/data"
#endif

namespace {

int g_failures = 0;

void expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        ++g_failures;
    } else {
        std::cout << "PASS: " << message << '\n';
    }
}

cv::Mat makeSyntheticBgr() {
    cv::Mat image(64, 80, CV_8UC3);
    for (int r = 0; r < image.rows; ++r) {
        for (int c = 0; c < image.cols; ++c) {
            image.at<cv::Vec3b>(r, c) = cv::Vec3b(
                static_cast<uchar>(c * 3),
                static_cast<uchar>(r * 4),
                static_cast<uchar>((r + c) % 256));
        }
    }
    return image;
}

std::string sampleImagePath() {
    return std::string(TEST_DATA_DIR) + "/sample.png";
}

}  // namespace

int main() {
    std::filesystem::create_directories(TEST_DATA_DIR);

    const cv::Mat synthetic = makeSyntheticBgr();
    const std::string path = sampleImagePath();
    if (!cv::imwrite(path, synthetic)) {
        std::cerr << "Could not write sample image to " << path << '\n';
        return 1;
    }

    // 1) Loading a valid image returns non-empty cv::Mat
    {
        cv::Mat loaded;
        std::string error;
        const bool ok = mit::ImageIO::load(path, loaded, &error);
        expect(ok && !loaded.empty(), "Loading a valid image returns non-empty cv::Mat");
    }

    // 2) Grayscale output is single-channel
    {
        mit::GrayscaleFilter filter;
        const cv::Mat gray = filter.apply(synthetic);
        expect(gray.channels() == 1 && !gray.empty(), "Grayscale output is single-channel");
    }

    // 3) Canny output is single-channel
    {
        mit::CannyEdgeFilter filter(50.0, 150.0);
        const cv::Mat edges = filter.apply(synthetic);
        expect(edges.channels() == 1 && !edges.empty(), "Canny output is single-channel");
    }

    // 4) Otsu threshold output is single-channel
    {
        mit::OtsuThresholdFilter filter;
        const cv::Mat binary = filter.apply(synthetic);
        expect(binary.channels() == 1 && !binary.empty(), "Otsu threshold output is single-channel");
    }

    // 5) Rotate transform returns non-empty output
    {
        mit::RotateTransform transform(30.0);
        const cv::Mat rotated = transform.apply(synthetic);
        expect(!rotated.empty(), "Rotate transform returns non-empty output");
    }

    // 6) K-means segmentation returns image with same dimensions as input
    {
        mit::KMeansSegmentationFilter filter(3);
        const cv::Mat segmented = filter.apply(synthetic);
        expect(!segmented.empty() && segmented.rows == synthetic.rows &&
                   segmented.cols == synthetic.cols,
               "K-means segmentation returns image with same dimensions as input");
    }

    // Smoke: ImageDocument + ImageProcessor integration
    {
        mit::ImageDocument doc;
        mit::OperationHistory history;
        mit::ImageProcessor processor(doc, history);
        std::string error;
        expect(doc.load(path, &error), "ImageDocument can load sample image");
        mit::GrayscaleFilter filter;
        expect(processor.applyFilter(filter, &error), "ImageProcessor applies grayscale filter");
        expect(doc.getCurrent().channels() == 1, "Processed document image is grayscale");
    }

    if (g_failures > 0) {
        std::cerr << g_failures << " test(s) failed.\n";
        return 1;
    }

    std::cout << "All tests passed.\n";
    return 0;
}
