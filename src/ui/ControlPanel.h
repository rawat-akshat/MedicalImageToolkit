#pragma once

#include <QWidget>
#include <QStringList>

class QComboBox;
class QDoubleSpinBox;
class QListWidget;
class QPushButton;
class QSlider;
class QSpinBox;

namespace mit {

/**
 * Side panel for filter/transform parameters and operation history.
 * Emits high-level requests; does not call OpenCV directly.
 */
class ControlPanel : public QWidget {
    Q_OBJECT

public:
    explicit ControlPanel(QWidget* parent = nullptr);

    void setHistory(const QStringList& operations);
    void clearHistoryView();

signals:
    void applyGrayscaleRequested();
    void applyGaussianBlurRequested(int kernelSize);
    void applyMedianFilterRequested(int kernelSize);
    void applyCannyRequested(double low, double high);
    void applySobelRequested();
    void applyHistogramEqualizationRequested();
    void applyThresholdRequested(double value);
    void applyOtsuRequested();
    void applyKMeansRequested(int k);

    void applyRotateRequested(double angleDegrees);
    void applyScaleRequested(double factor);
    void applyAffineRequested();

    void clearHistoryRequested();
    void undoRequested();
    void resetRequested();
    void showHistogramRequested();

private:
    void buildUi();

    QSpinBox* gaussianKernelSpin_ = nullptr;
    QSpinBox* medianKernelSpin_ = nullptr;
    QDoubleSpinBox* cannyLowSpin_ = nullptr;
    QDoubleSpinBox* cannyHighSpin_ = nullptr;
    QSlider* thresholdSlider_ = nullptr;
    QSpinBox* thresholdSpin_ = nullptr;
    QSpinBox* kmeansSpin_ = nullptr;
    QDoubleSpinBox* rotateSpin_ = nullptr;
    QDoubleSpinBox* scaleSpin_ = nullptr;
    QListWidget* historyList_ = nullptr;
};

}  // namespace mit
