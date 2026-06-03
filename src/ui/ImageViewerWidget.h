#pragma once

#include "annotations/AnnotationManager.h"

#include <QWidget>
#include <opencv2/core.hpp>

namespace mit {

enum class ViewerToolMode {
    Pan,
    DrawLine,
    DrawRectangle,
    Measure
};

/**
 * Custom image canvas with zoom/pan, annotation overlays, and pixel measurement.
 */
class ImageViewerWidget : public QWidget {
    Q_OBJECT

public:
    explicit ImageViewerWidget(QWidget* parent = nullptr);

    void setImage(const cv::Mat& image);
    void clearImage();

    void zoomIn();
    void zoomOut();
    void fitToWindow();
    void clearAnnotations();

    void setToolMode(ViewerToolMode mode);
    ViewerToolMode toolMode() const { return toolMode_; }

    AnnotationManager& annotationManager() { return annotations_; }

signals:
    void statusMessage(const QString& message);

protected:
    void paintEvent(QPaintEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    QPointF widgetToImage(const QPointF& widgetPos) const;
    QPointF imageToWidget(const QPointF& imagePos) const;
    void clampPan();
    void updatePixmap();
    void drawAnnotations(QPainter& painter) const;

    cv::Mat image_;
    QPixmap pixmap_;
    double scale_ = 1.0;
    QPointF panOffset_{0.0, 0.0};
    bool panning_ = false;
    QPoint lastMousePos_;

    ViewerToolMode toolMode_ = ViewerToolMode::Pan;
    bool drawing_ = false;
    QPointF drawStartImage_;
    QPointF drawCurrentImage_;

    int measureClickCount_ = 0;
    QPointF measureFirstPoint_;

    AnnotationManager annotations_;
    bool fitPending_ = true;
};

}  // namespace mit
