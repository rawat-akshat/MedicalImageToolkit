#pragma once

#include <QWidget>
#include <opencv2/core.hpp>
#include <vector>

namespace mit {

/**
 * Simple bar chart of an 8-bit grayscale intensity histogram.
 */
class HistogramWidget : public QWidget {
    Q_OBJECT

public:
    explicit HistogramWidget(QWidget* parent = nullptr);

    void setImage(const cv::Mat& image);
    void clear();

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void computeHistogram(const cv::Mat& gray);

    std::vector<int> bins_;
    int maxCount_ = 0;
};

}  // namespace mit
