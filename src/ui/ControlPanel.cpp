#include "ui/ControlPanel.h"

#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QSlider>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QtGlobal>

namespace mit {

ControlPanel::ControlPanel(QWidget* parent) : QWidget(parent) {
    buildUi();
}

void ControlPanel::buildUi() {
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(8, 8, 8, 8);
    root->setSpacing(10);

    // Filters
    auto* filtersBox = new QGroupBox(tr("Image Processing"), this);
    auto* filtersLayout = new QVBoxLayout(filtersBox);

    auto* grayscaleBtn = new QPushButton(tr("Grayscale"), filtersBox);
    connect(grayscaleBtn, &QPushButton::clicked, this, &ControlPanel::applyGrayscaleRequested);
    filtersLayout->addWidget(grayscaleBtn);

    auto* gaussianRow = new QHBoxLayout();
    gaussianKernelSpin_ = new QSpinBox(filtersBox);
    gaussianKernelSpin_->setRange(1, 31);
    gaussianKernelSpin_->setSingleStep(2);
    gaussianKernelSpin_->setValue(5);
    auto* gaussianBtn = new QPushButton(tr("Gaussian Blur"), filtersBox);
    connect(gaussianBtn, &QPushButton::clicked, this, [this]() {
        emit applyGaussianBlurRequested(gaussianKernelSpin_->value());
    });
    gaussianRow->addWidget(new QLabel(tr("k"), filtersBox));
    gaussianRow->addWidget(gaussianKernelSpin_);
    gaussianRow->addWidget(gaussianBtn, 1);
    filtersLayout->addLayout(gaussianRow);

    auto* medianRow = new QHBoxLayout();
    medianKernelSpin_ = new QSpinBox(filtersBox);
    medianKernelSpin_->setRange(3, 31);
    medianKernelSpin_->setSingleStep(2);
    medianKernelSpin_->setValue(5);
    auto* medianBtn = new QPushButton(tr("Median Filter"), filtersBox);
    connect(medianBtn, &QPushButton::clicked, this, [this]() {
        emit applyMedianFilterRequested(medianKernelSpin_->value());
    });
    medianRow->addWidget(new QLabel(tr("k"), filtersBox));
    medianRow->addWidget(medianKernelSpin_);
    medianRow->addWidget(medianBtn, 1);
    filtersLayout->addLayout(medianRow);

    auto* cannyForm = new QFormLayout();
    cannyLowSpin_ = new QDoubleSpinBox(filtersBox);
    cannyLowSpin_->setRange(0.0, 255.0);
    cannyLowSpin_->setValue(50.0);
    cannyHighSpin_ = new QDoubleSpinBox(filtersBox);
    cannyHighSpin_->setRange(0.0, 255.0);
    cannyHighSpin_->setValue(150.0);
    cannyForm->addRow(tr("Canny low"), cannyLowSpin_);
    cannyForm->addRow(tr("Canny high"), cannyHighSpin_);
    filtersLayout->addLayout(cannyForm);
    auto* cannyBtn = new QPushButton(tr("Canny Edge Detection"), filtersBox);
    connect(cannyBtn, &QPushButton::clicked, this, [this]() {
        emit applyCannyRequested(cannyLowSpin_->value(), cannyHighSpin_->value());
    });
    filtersLayout->addWidget(cannyBtn);

    auto* sobelBtn = new QPushButton(tr("Sobel Edge Detection"), filtersBox);
    connect(sobelBtn, &QPushButton::clicked, this, &ControlPanel::applySobelRequested);
    filtersLayout->addWidget(sobelBtn);

    auto* histEqBtn = new QPushButton(tr("Histogram Equalization"), filtersBox);
    connect(histEqBtn, &QPushButton::clicked, this, &ControlPanel::applyHistogramEqualizationRequested);
    filtersLayout->addWidget(histEqBtn);

    auto* threshRow = new QHBoxLayout();
    thresholdSlider_ = new QSlider(Qt::Horizontal, filtersBox);
    thresholdSlider_->setRange(0, 255);
    thresholdSlider_->setValue(128);
    thresholdSpin_ = new QSpinBox(filtersBox);
    thresholdSpin_->setRange(0, 255);
    thresholdSpin_->setValue(128);
    connect(thresholdSlider_, &QSlider::valueChanged, thresholdSpin_, &QSpinBox::setValue);
    connect(thresholdSpin_, QOverload<int>::of(&QSpinBox::valueChanged), thresholdSlider_,
            &QSlider::setValue);
    auto* threshBtn = new QPushButton(tr("Binary Threshold"), filtersBox);
    connect(threshBtn, &QPushButton::clicked, this, [this]() {
        emit applyThresholdRequested(static_cast<double>(thresholdSpin_->value()));
    });
    threshRow->addWidget(thresholdSlider_, 1);
    threshRow->addWidget(thresholdSpin_);
    filtersLayout->addLayout(threshRow);
    filtersLayout->addWidget(threshBtn);

    auto* otsuBtn = new QPushButton(tr("Otsu Threshold"), filtersBox);
    connect(otsuBtn, &QPushButton::clicked, this, &ControlPanel::applyOtsuRequested);
    filtersLayout->addWidget(otsuBtn);

    auto* kmeansRow = new QHBoxLayout();
    kmeansSpin_ = new QSpinBox(filtersBox);
    kmeansSpin_->setRange(2, 10);
    kmeansSpin_->setValue(3);
    auto* kmeansBtn = new QPushButton(tr("K-Means Segmentation"), filtersBox);
    connect(kmeansBtn, &QPushButton::clicked, this, [this]() {
        emit applyKMeansRequested(kmeansSpin_->value());
    });
    kmeansRow->addWidget(new QLabel(tr("K"), filtersBox));
    kmeansRow->addWidget(kmeansSpin_);
    kmeansRow->addWidget(kmeansBtn, 1);
    filtersLayout->addLayout(kmeansRow);

    root->addWidget(filtersBox);

    // Transforms
    auto* transformsBox = new QGroupBox(tr("Geometric Transforms"), this);
    auto* transformsLayout = new QVBoxLayout(transformsBox);

    auto* rotateRow = new QHBoxLayout();
    rotateSpin_ = new QDoubleSpinBox(transformsBox);
    rotateSpin_->setRange(-360.0, 360.0);
    rotateSpin_->setValue(45.0);
    rotateSpin_->setSuffix(tr(" deg"));
    auto* rotateBtn = new QPushButton(tr("Rotate"), transformsBox);
    connect(rotateBtn, &QPushButton::clicked, this, [this]() {
        emit applyRotateRequested(rotateSpin_->value());
    });
    rotateRow->addWidget(rotateSpin_);
    rotateRow->addWidget(rotateBtn, 1);
    transformsLayout->addLayout(rotateRow);

    auto* scaleRow = new QHBoxLayout();
    scaleSpin_ = new QDoubleSpinBox(transformsBox);
    scaleSpin_->setRange(0.1, 5.0);
    scaleSpin_->setSingleStep(0.1);
    scaleSpin_->setValue(1.5);
    auto* scaleBtn = new QPushButton(tr("Scale"), transformsBox);
    connect(scaleBtn, &QPushButton::clicked, this, [this]() {
        emit applyScaleRequested(scaleSpin_->value());
    });
    scaleRow->addWidget(scaleSpin_);
    scaleRow->addWidget(scaleBtn, 1);
    transformsLayout->addLayout(scaleRow);

    auto* affineBtn = new QPushButton(tr("Affine Transform"), transformsBox);
    connect(affineBtn, &QPushButton::clicked, this, &ControlPanel::applyAffineRequested);
    transformsLayout->addWidget(affineBtn);

    root->addWidget(transformsBox);

    // History
    auto* historyBox = new QGroupBox(tr("Operation History"), this);
    auto* historyLayout = new QVBoxLayout(historyBox);
    historyList_ = new QListWidget(historyBox);
    historyLayout->addWidget(historyList_);

    auto* historyBtns = new QHBoxLayout();
    auto* clearHistBtn = new QPushButton(tr("Clear History"), historyBox);
    auto* undoBtn = new QPushButton(tr("Undo Last"), historyBox);
    auto* resetBtn = new QPushButton(tr("Reset Image"), historyBox);
    connect(clearHistBtn, &QPushButton::clicked, this, &ControlPanel::clearHistoryRequested);
    connect(undoBtn, &QPushButton::clicked, this, &ControlPanel::undoRequested);
    connect(resetBtn, &QPushButton::clicked, this, &ControlPanel::resetRequested);
    historyBtns->addWidget(clearHistBtn);
    historyBtns->addWidget(undoBtn);
    historyBtns->addWidget(resetBtn);
    historyLayout->addLayout(historyBtns);
    root->addWidget(historyBox);

    auto* histBtn = new QPushButton(tr("Show Histogram"), this);
    connect(histBtn, &QPushButton::clicked, this, &ControlPanel::showHistogramRequested);
    root->addWidget(histBtn);

    root->addStretch(1);
    setMinimumWidth(280);
    setMaximumWidth(360);
}

void ControlPanel::setHistory(const QStringList& operations) {
    historyList_->clear();
    historyList_->addItems(operations);
    if (!operations.isEmpty()) {
        historyList_->scrollToBottom();
    }
}

void ControlPanel::clearHistoryView() {
    historyList_->clear();
}

}  // namespace mit
