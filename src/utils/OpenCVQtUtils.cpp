#include "utils/OpenCVQtUtils.h"

#include <opencv2/imgproc.hpp>

namespace mit {

QImage OpenCVQtUtils::matToQImage(const cv::Mat& mat) {
    if (mat.empty()) {
        return {};
    }

    cv::Mat display;
    switch (mat.channels()) {
        case 1:
            display = mat;
            break;
        case 3:
            cv::cvtColor(mat, display, cv::COLOR_BGR2RGB);
            break;
        case 4:
            cv::cvtColor(mat, display, cv::COLOR_BGRA2RGBA);
            break;
        default:
            return {};
    }

    QImage::Format format = QImage::Format_Invalid;
    if (display.channels() == 1) {
        format = QImage::Format_Grayscale8;
    } else if (display.channels() == 3) {
        format = QImage::Format_RGB888;
    } else if (display.channels() == 4) {
        format = QImage::Format_RGBA8888;
    }

    // Deep copy so Qt owns a stable buffer independent of the cv::Mat lifetime.
    QImage image(display.data, display.cols, display.rows,
                 static_cast<int>(display.step), format);
    return image.copy();
}

cv::Mat OpenCVQtUtils::qImageToMat(const QImage& image) {
    if (image.isNull()) {
        return {};
    }

    QImage converted = image.convertToFormat(QImage::Format_RGB888);
    cv::Mat mat(converted.height(), converted.width(), CV_8UC3,
                const_cast<uchar*>(converted.bits()),
                static_cast<size_t>(converted.bytesPerLine()));
    cv::Mat bgr;
    cv::cvtColor(mat, bgr, cv::COLOR_RGB2BGR);
    return bgr.clone();
}

}  // namespace mit
