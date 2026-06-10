#pragma once

#include <QMainWindow>
#include <memory>

#include "core/ImageDocument.h"
#include "core/ImageProcessor.h"
#include "core/OperationHistory.h"

class QLabel;
class QCheckBox;
class QDockWidget;

namespace mit {

class ControlPanel;
class ImageViewerWidget;
class HistogramWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void openImage();
    void saveImage();
    void resetImage();
    void clearHistory();
    void undoLast();
    void toggleProcessedOnly(bool enabled);
    void showHistogramDock();
    void refreshViews();
    void updateMetadataLabel();
    void updateHistoryPanel();

    void onGrayscale();
    void onGaussian(int kernel);
    void onMedian(int kernel);
    void onCanny(double low, double high);
    void onSobel();
    void onHistEq();
    void onThreshold(double value);
    void onOtsu();
    void onKMeans(int k);
    void onRotate(double angle);
    void onScale(double factor);
    void onAffine();

private:
    void buildUi();
    void buildMenus();
    void connectControlPanel();
    void setStatus(const QString& message, bool isError = false);
    bool ensureImageLoaded();

    ImageDocument document_;
    OperationHistory history_;
    std::unique_ptr<ImageProcessor> processor_;

    ControlPanel* controlPanel_ = nullptr;
    ImageViewerWidget* originalViewer_ = nullptr;
    ImageViewerWidget* processedViewer_ = nullptr;
    QWidget* dualViewContainer_ = nullptr;
    QCheckBox* processedOnlyCheck_ = nullptr;
    QLabel* metadataLabel_ = nullptr;
    HistogramWidget* histogramWidget_ = nullptr;
    QDockWidget* histogramDock_ = nullptr;
};

}  // namespace mit
