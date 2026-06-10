#include "app/MainWindow.h"

#include "filters/CannyEdgeFilter.h"
#include "filters/GaussianBlurFilter.h"
#include "filters/GrayscaleFilter.h"
#include "filters/HistogramEqualizationFilter.h"
#include "filters/KMeansSegmentationFilter.h"
#include "filters/MedianFilter.h"
#include "filters/OtsuThresholdFilter.h"
#include "filters/SobelEdgeFilter.h"
#include "filters/ThresholdFilter.h"
#include "transforms/AffineTransform.h"
#include "transforms/RotateTransform.h"
#include "transforms/ScaleTransform.h"
#include "ui/ControlPanel.h"
#include "ui/HistogramWidget.h"
#include "ui/ImageViewerWidget.h"

#include <QAction>
#include <QCheckBox>
#include <QDockWidget>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QMenuBar>
#include <QStatusBar>
#include <QToolBar>
#include <QVBoxLayout>
#include <QWidget>

namespace mit {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    processor_ = std::make_unique<ImageProcessor>(document_, history_);
    setWindowTitle(tr("Medical Image Viewer and Processing Toolkit"));
    resize(1400, 900);
    buildUi();
    buildMenus();
    connectControlPanel();
    setStatus(tr("Ready. Open an image to begin."));
}

void MainWindow::buildUi() {
    auto* central = new QWidget(this);
    auto* root = new QHBoxLayout(central);
    root->setContentsMargins(6, 6, 6, 6);
    root->setSpacing(8);

    controlPanel_ = new ControlPanel(central);
    root->addWidget(controlPanel_);

    auto* viewColumn = new QVBoxLayout();
    auto* toolbarRow = new QHBoxLayout();

    processedOnlyCheck_ = new QCheckBox(tr("Processed view only"), central);
    connect(processedOnlyCheck_, &QCheckBox::toggled, this, &MainWindow::toggleProcessedOnly);
    toolbarRow->addWidget(processedOnlyCheck_);

    auto* zoomInBtn = new QAction(tr("Zoom In"), this);
    auto* zoomOutBtn = new QAction(tr("Zoom Out"), this);
    auto* fitBtn = new QAction(tr("Fit"), this);
    auto* clearAnnBtn = new QAction(tr("Clear Annotations"), this);

    auto* toolBar = addToolBar(tr("View"));
    toolBar->addAction(zoomInBtn);
    toolBar->addAction(zoomOutBtn);
    toolBar->addAction(fitBtn);
    toolBar->addSeparator();

    auto* panAct = toolBar->addAction(tr("Pan"));
    auto* lineAct = toolBar->addAction(tr("Line"));
    auto* rectAct = toolBar->addAction(tr("Rectangle"));
    auto* measureAct = toolBar->addAction(tr("Measure"));
    toolBar->addSeparator();
    toolBar->addAction(clearAnnBtn);

    toolbarRow->addStretch(1);
    viewColumn->addLayout(toolbarRow);

    dualViewContainer_ = new QWidget(central);
    auto* dualLayout = new QHBoxLayout(dualViewContainer_);
    dualLayout->setContentsMargins(0, 0, 0, 0);
    dualLayout->setSpacing(8);

    auto* originalCol = new QVBoxLayout();
    originalCol->addWidget(new QLabel(tr("Original"), dualViewContainer_));
    originalViewer_ = new ImageViewerWidget(dualViewContainer_);
    originalCol->addWidget(originalViewer_, 1);

    auto* processedCol = new QVBoxLayout();
    processedCol->addWidget(new QLabel(tr("Processed"), dualViewContainer_));
    processedViewer_ = new ImageViewerWidget(dualViewContainer_);
    processedCol->addWidget(processedViewer_, 1);

    dualLayout->addLayout(originalCol, 1);
    dualLayout->addLayout(processedCol, 1);
    viewColumn->addWidget(dualViewContainer_, 1);

    metadataLabel_ = new QLabel(tr("No image loaded"), central);
    metadataLabel_->setWordWrap(true);
    metadataLabel_->setStyleSheet("QLabel { color: #c8d0d8; padding: 4px; }");
    viewColumn->addWidget(metadataLabel_);

    root->addLayout(viewColumn, 1);
    setCentralWidget(central);

    histogramWidget_ = new HistogramWidget(this);
    histogramDock_ = new QDockWidget(tr("Histogram"), this);
    histogramDock_->setWidget(histogramWidget_);
    histogramDock_->setAllowedAreas(Qt::BottomDockWidgetArea | Qt::RightDockWidgetArea);
    addDockWidget(Qt::BottomDockWidgetArea, histogramDock_);
    histogramDock_->hide();

    connect(zoomInBtn, &QAction::triggered, this, [this]() {
        processedViewer_->zoomIn();
        if (!processedOnlyCheck_->isChecked()) {
            originalViewer_->zoomIn();
        }
    });
    connect(zoomOutBtn, &QAction::triggered, this, [this]() {
        processedViewer_->zoomOut();
        if (!processedOnlyCheck_->isChecked()) {
            originalViewer_->zoomOut();
        }
    });
    connect(fitBtn, &QAction::triggered, this, [this]() {
        processedViewer_->fitToWindow();
        if (!processedOnlyCheck_->isChecked()) {
            originalViewer_->fitToWindow();
        }
    });
    connect(clearAnnBtn, &QAction::triggered, this, [this]() {
        processedViewer_->clearAnnotations();
        originalViewer_->clearAnnotations();
    });
    connect(panAct, &QAction::triggered, this, [this]() {
        processedViewer_->setToolMode(ViewerToolMode::Pan);
        originalViewer_->setToolMode(ViewerToolMode::Pan);
    });
    connect(lineAct, &QAction::triggered, this, [this]() {
        processedViewer_->setToolMode(ViewerToolMode::DrawLine);
        originalViewer_->setToolMode(ViewerToolMode::DrawLine);
    });
    connect(rectAct, &QAction::triggered, this, [this]() {
        processedViewer_->setToolMode(ViewerToolMode::DrawRectangle);
        originalViewer_->setToolMode(ViewerToolMode::DrawRectangle);
    });
    connect(measureAct, &QAction::triggered, this, [this]() {
        processedViewer_->setToolMode(ViewerToolMode::Measure);
        originalViewer_->setToolMode(ViewerToolMode::Measure);
    });

    connect(processedViewer_, &ImageViewerWidget::statusMessage, this, [this](const QString& msg) {
        setStatus(msg);
    });
    connect(originalViewer_, &ImageViewerWidget::statusMessage, this, [this](const QString& msg) {
        setStatus(msg);
    });
}

void MainWindow::buildMenus() {
    auto* fileMenu = menuBar()->addMenu(tr("&File"));
    fileMenu->addAction(tr("&Open..."), QKeySequence::Open, this, &MainWindow::openImage);
    fileMenu->addAction(tr("&Save Processed..."), QKeySequence::Save, this, &MainWindow::saveImage);
    fileMenu->addSeparator();
    fileMenu->addAction(tr("E&xit"), QKeySequence::Quit, this, &QWidget::close);

    auto* editMenu = menuBar()->addMenu(tr("&Edit"));
    editMenu->addAction(tr("&Reset to Original"), this, &MainWindow::resetImage);
    editMenu->addAction(tr("&Undo Last"), this, &MainWindow::undoLast);
    editMenu->addAction(tr("Clear &History"), this, &MainWindow::clearHistory);

    auto* viewMenu = menuBar()->addMenu(tr("&View"));
    viewMenu->addAction(tr("&Histogram"), this, &MainWindow::showHistogramDock);
}

void MainWindow::connectControlPanel() {
    connect(controlPanel_, &ControlPanel::applyGrayscaleRequested, this, &MainWindow::onGrayscale);
    connect(controlPanel_, &ControlPanel::applyGaussianBlurRequested, this, &MainWindow::onGaussian);
    connect(controlPanel_, &ControlPanel::applyMedianFilterRequested, this, &MainWindow::onMedian);
    connect(controlPanel_, &ControlPanel::applyCannyRequested, this, &MainWindow::onCanny);
    connect(controlPanel_, &ControlPanel::applySobelRequested, this, &MainWindow::onSobel);
    connect(controlPanel_, &ControlPanel::applyHistogramEqualizationRequested, this, &MainWindow::onHistEq);
    connect(controlPanel_, &ControlPanel::applyThresholdRequested, this, &MainWindow::onThreshold);
    connect(controlPanel_, &ControlPanel::applyOtsuRequested, this, &MainWindow::onOtsu);
    connect(controlPanel_, &ControlPanel::applyKMeansRequested, this, &MainWindow::onKMeans);
    connect(controlPanel_, &ControlPanel::applyRotateRequested, this, &MainWindow::onRotate);
    connect(controlPanel_, &ControlPanel::applyScaleRequested, this, &MainWindow::onScale);
    connect(controlPanel_, &ControlPanel::applyAffineRequested, this, &MainWindow::onAffine);
    connect(controlPanel_, &ControlPanel::clearHistoryRequested, this, &MainWindow::clearHistory);
    connect(controlPanel_, &ControlPanel::undoRequested, this, &MainWindow::undoLast);
    connect(controlPanel_, &ControlPanel::resetRequested, this, &MainWindow::resetImage);
    connect(controlPanel_, &ControlPanel::showHistogramRequested, this, &MainWindow::showHistogramDock);
}

void MainWindow::setStatus(const QString& message, bool isError) {
    statusBar()->showMessage(message, isError ? 8000 : 5000);
    if (isError) {
        QMessageBox::warning(this, tr("Medical Image Toolkit"), message);
    }
}

bool MainWindow::ensureImageLoaded() {
    if (document_.isEmpty()) {
        setStatus(tr("No image loaded. Please open an image first."), true);
        return false;
    }
    return true;
}

void MainWindow::openImage() {
    const QString path = QFileDialog::getOpenFileName(
        this, tr("Open Image"), QString(),
        tr("Images (*.png *.jpg *.jpeg *.bmp);;All Files (*)"));
    if (path.isEmpty()) {
        return;
    }

    std::string error;
    if (!document_.load(path.toStdString(), &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }

    history_.clear();
    refreshViews();
    updateHistoryPanel();
    setStatus(tr("Loaded: %1").arg(path));
}

void MainWindow::saveImage() {
    if (!ensureImageLoaded()) {
        return;
    }

    const QString path = QFileDialog::getSaveFileName(
        this, tr("Save Processed Image"), QString(),
        tr("PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp)"));
    if (path.isEmpty()) {
        return;
    }

    std::string error;
    if (!document_.save(path.toStdString(), &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    setStatus(tr("Saved processed image to %1").arg(path));
}

void MainWindow::resetImage() {
    if (!ensureImageLoaded()) {
        return;
    }
    processor_->resetToOriginal();
    refreshViews();
    updateHistoryPanel();
    setStatus(tr("Reset processed image to original."));
}

void MainWindow::clearHistory() {
    processor_->clearHistory();
    updateHistoryPanel();
    setStatus(tr("Operation history cleared."));
}

void MainWindow::undoLast() {
    if (!ensureImageLoaded()) {
        return;
    }
    std::string info;
    if (!processor_->undoLast(&info)) {
        setStatus(QString::fromStdString(info), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    setStatus(QString::fromStdString(info));
}

void MainWindow::toggleProcessedOnly(bool enabled) {
    // Hide original column widgets while keeping processed expanded.
    if (auto* layout = qobject_cast<QHBoxLayout*>(dualViewContainer_->layout())) {
        if (QLayoutItem* item = layout->itemAt(0)) {
            if (QLayout* col = item->layout()) {
                for (int i = 0; i < col->count(); ++i) {
                    if (QWidget* w = col->itemAt(i)->widget()) {
                        w->setVisible(!enabled);
                    }
                }
            }
        }
    }
    processedViewer_->fitToWindow();
}

void MainWindow::showHistogramDock() {
    if (!document_.getCurrent().empty()) {
        histogramWidget_->setImage(document_.getCurrent());
    }
    histogramDock_->show();
    histogramDock_->raise();
}

void MainWindow::refreshViews() {
    originalViewer_->setImage(document_.getOriginal());
    processedViewer_->setImage(document_.getCurrent());
    updateMetadataLabel();
    if (histogramDock_->isVisible()) {
        histogramWidget_->setImage(document_.getCurrent());
    }
}

void MainWindow::updateMetadataLabel() {
    if (document_.isEmpty()) {
        metadataLabel_->setText(tr("No image loaded"));
        return;
    }
    const ImageMetadata meta = document_.metadata();
    metadataLabel_->setText(
        tr("Path: %1\nSize: %2 x %3   Channels: %4")
            .arg(QString::fromStdString(meta.filePath))
            .arg(meta.width)
            .arg(meta.height)
            .arg(meta.channels));
}

void MainWindow::updateHistoryPanel() {
    QStringList items;
    for (const auto& name : history_.operations()) {
        items << QString::fromStdString(name);
    }
    controlPanel_->setHistory(items);
}

void MainWindow::onGrayscale() {
    if (!ensureImageLoaded()) return;
    GrayscaleFilter filter;
    std::string error;
    if (!processor_->applyFilter(filter, &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    histogramWidget_->setImage(document_.getCurrent());
    setStatus(tr("Applied grayscale conversion."));
}

void MainWindow::onGaussian(int kernel) {
    if (!ensureImageLoaded()) return;
    GaussianBlurFilter filter(kernel);
    std::string error;
    if (!processor_->applyFilter(filter, &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    setStatus(tr("Applied Gaussian blur."));
}

void MainWindow::onMedian(int kernel) {
    if (!ensureImageLoaded()) return;
    MedianFilter filter(kernel);
    std::string error;
    if (!processor_->applyFilter(filter, &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    setStatus(tr("Applied median filter."));
}

void MainWindow::onCanny(double low, double high) {
    if (!ensureImageLoaded()) return;
    CannyEdgeFilter filter(low, high);
    std::string error;
    if (!processor_->applyFilter(filter, &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    setStatus(tr("Applied Canny edge detection."));
}

void MainWindow::onSobel() {
    if (!ensureImageLoaded()) return;
    SobelEdgeFilter filter;
    std::string error;
    if (!processor_->applyFilter(filter, &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    setStatus(tr("Applied Sobel edge detection."));
}

void MainWindow::onHistEq() {
    if (!ensureImageLoaded()) return;
    HistogramEqualizationFilter filter;
    std::string error;
    if (!processor_->applyFilter(filter, &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    histogramWidget_->setImage(document_.getCurrent());
    if (!histogramDock_->isVisible()) {
        histogramDock_->show();
    }
    setStatus(tr("Applied histogram equalization."));
}

void MainWindow::onThreshold(double value) {
    if (!ensureImageLoaded()) return;
    ThresholdFilter filter(value);
    std::string error;
    if (!processor_->applyFilter(filter, &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    setStatus(tr("Applied binary threshold."));
}

void MainWindow::onOtsu() {
    if (!ensureImageLoaded()) return;
    OtsuThresholdFilter filter;
    std::string error;
    if (!processor_->applyFilter(filter, &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    setStatus(tr("Applied Otsu threshold."));
}

void MainWindow::onKMeans(int k) {
    if (!ensureImageLoaded()) return;
    KMeansSegmentationFilter filter(k);
    std::string error;
    if (!processor_->applyFilter(filter, &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    setStatus(tr("Applied K-means segmentation."));
}

void MainWindow::onRotate(double angle) {
    if (!ensureImageLoaded()) return;
    RotateTransform transform(angle);
    std::string error;
    if (!processor_->applyTransform(transform, &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    setStatus(tr("Applied rotation."));
}

void MainWindow::onScale(double factor) {
    if (!ensureImageLoaded()) return;
    ScaleTransform transform(factor);
    std::string error;
    if (!processor_->applyTransform(transform, &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    setStatus(tr("Applied scaling."));
}

void MainWindow::onAffine() {
    if (!ensureImageLoaded()) return;
    AffineTransform transform;
    std::string error;
    if (!processor_->applyTransform(transform, &error)) {
        setStatus(QString::fromStdString(error), true);
        return;
    }
    refreshViews();
    updateHistoryPanel();
    setStatus(tr("Applied affine transform."));
}

}  // namespace mit
