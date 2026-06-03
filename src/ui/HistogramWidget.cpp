#include "ui/HistogramWidget.h"

#include <QPainter>
#include <QPaintEvent>
#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <cmath>

namespace mit {

HistogramWidget::HistogramWidget(QWidget* parent) : QWidget(parent) {
    setMinimumHeight(140);
    setMinimumWidth(200);
    bins_.assign(256, 0);
}

void HistogramWidget::setImage(const cv::Mat& image) {
    if (image.empty()) {
        clear();
        return;
    }

    cv::Mat gray;
    if (image.channels() == 1) {
        gray = image;
    } else {
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    }
    computeHistogram(gray);
    update();
}

void HistogramWidget::clear() {
    bins_.assign(256, 0);
    maxCount_ = 0;
    update();
}

void HistogramWidget::computeHistogram(const cv::Mat& gray) {
    bins_.assign(256, 0);
    maxCount_ = 0;

    for (int r = 0; r < gray.rows; ++r) {
        const uchar* row = gray.ptr<uchar>(r);
        for (int c = 0; c < gray.cols; ++c) {
            ++bins_[row[c]];
        }
    }

    for (int count : bins_) {
        maxCount_ = std::max(maxCount_, count);
    }
}

void HistogramWidget::paintEvent(QPaintEvent* /*event*/) {
    QPainter painter(this);
    painter.fillRect(rect(), QColor(22, 26, 32));

    painter.setPen(QColor(180, 190, 200));
    painter.drawText(8, 18, tr("Grayscale Histogram"));

    if (maxCount_ <= 0) {
        painter.drawText(rect(), Qt::AlignCenter, tr("No histogram data"));
        return;
    }

    const int top = 28;
    const int bottom = height() - 16;
    const int left = 12;
    const int right = width() - 12;
    const int plotHeight = std::max(1, bottom - top);
    const int plotWidth = std::max(1, right - left);

    painter.setPen(QColor(60, 70, 80));
    painter.drawRect(left, top, plotWidth, plotHeight);

    const double barWidth = static_cast<double>(plotWidth) / 256.0;
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(90, 170, 255));

    for (int i = 0; i < 256; ++i) {
        const double ratio = static_cast<double>(bins_[i]) / static_cast<double>(maxCount_);
        const int barH = static_cast<int>(ratio * plotHeight);
        const int x = left + static_cast<int>(i * barWidth);
        const int w = std::max(1, static_cast<int>(std::ceil(barWidth)));
        painter.drawRect(x, bottom - barH, w, barH);
    }
}

}  // namespace mit
