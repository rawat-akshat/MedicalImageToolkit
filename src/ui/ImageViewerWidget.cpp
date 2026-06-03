#include "ui/ImageViewerWidget.h"

#include "utils/OpenCVQtUtils.h"

#include <QPainter>
#include <QPaintEvent>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QtMath>

#include <cmath>
#include <variant>

namespace mit {

ImageViewerWidget::ImageViewerWidget(QWidget* parent) : QWidget(parent) {
    setMinimumSize(240, 180);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setBackgroundRole(QPalette::Dark);
    setAutoFillBackground(true);
}

void ImageViewerWidget::setImage(const cv::Mat& image) {
    image_ = image.clone();
    updatePixmap();
    if (fitPending_) {
        fitToWindow();
        fitPending_ = false;
    }
    update();
}

void ImageViewerWidget::clearImage() {
    image_.release();
    pixmap_ = QPixmap();
    annotations_.clear();
    fitPending_ = true;
    update();
}

void ImageViewerWidget::updatePixmap() {
    if (image_.empty()) {
        pixmap_ = QPixmap();
        return;
    }
    const QImage qimage = OpenCVQtUtils::matToQImage(image_);
    pixmap_ = QPixmap::fromImage(qimage);
}

void ImageViewerWidget::zoomIn() {
    scale_ = std::min(scale_ * 1.25, 20.0);
    clampPan();
    update();
}

void ImageViewerWidget::zoomOut() {
    scale_ = std::max(scale_ / 1.25, 0.05);
    clampPan();
    update();
}

void ImageViewerWidget::fitToWindow() {
    if (pixmap_.isNull() || width() <= 0 || height() <= 0) {
        return;
    }
    const double sx = static_cast<double>(width()) / pixmap_.width();
    const double sy = static_cast<double>(height()) / pixmap_.height();
    scale_ = std::min(sx, sy) * 0.98;
    panOffset_ = QPointF(
        (width() - pixmap_.width() * scale_) * 0.5,
        (height() - pixmap_.height() * scale_) * 0.5);
    update();
}

void ImageViewerWidget::clearAnnotations() {
    annotations_.clear();
    measureClickCount_ = 0;
    drawing_ = false;
    update();
    emit statusMessage(tr("Annotations cleared."));
}

void ImageViewerWidget::setToolMode(ViewerToolMode mode) {
    toolMode_ = mode;
    drawing_ = false;
    measureClickCount_ = 0;
    update();
}

QPointF ImageViewerWidget::widgetToImage(const QPointF& widgetPos) const {
    return QPointF((widgetPos.x() - panOffset_.x()) / scale_,
                   (widgetPos.y() - panOffset_.y()) / scale_);
}

QPointF ImageViewerWidget::imageToWidget(const QPointF& imagePos) const {
    return QPointF(imagePos.x() * scale_ + panOffset_.x(),
                   imagePos.y() * scale_ + panOffset_.y());
}

void ImageViewerWidget::clampPan() {
    // Allow free panning; nothing strict required beyond avoiding NaNs.
    if (!std::isfinite(panOffset_.x()) || !std::isfinite(panOffset_.y())) {
        panOffset_ = QPointF(0.0, 0.0);
    }
}

void ImageViewerWidget::paintEvent(QPaintEvent* /*event*/) {
    QPainter painter(this);
    painter.fillRect(rect(), QColor(28, 32, 38));

    if (pixmap_.isNull()) {
        painter.setPen(QColor(160, 170, 180));
        painter.drawText(rect(), Qt::AlignCenter, tr("No image loaded"));
        return;
    }

    painter.setRenderHint(QPainter::SmoothPixmapTransform, scale_ < 2.0);
    const QRectF target(panOffset_.x(), panOffset_.y(),
                        pixmap_.width() * scale_, pixmap_.height() * scale_);
    painter.drawPixmap(target.toRect(), pixmap_);

    drawAnnotations(painter);

    if (drawing_ && (toolMode_ == ViewerToolMode::DrawLine ||
                     toolMode_ == ViewerToolMode::DrawRectangle)) {
        painter.setPen(QPen(QColor(0, 220, 180), 2, Qt::DashLine));
        const QPointF a = imageToWidget(drawStartImage_);
        const QPointF b = imageToWidget(drawCurrentImage_);
        if (toolMode_ == ViewerToolMode::DrawLine) {
            painter.drawLine(a, b);
        } else {
            painter.drawRect(QRectF(a, b).normalized());
        }
    }

    if (toolMode_ == ViewerToolMode::Measure && measureClickCount_ == 1) {
        painter.setPen(QPen(QColor(255, 200, 60), 2));
        const QPointF a = imageToWidget(measureFirstPoint_);
        painter.drawEllipse(a, 4, 4);
    }
}

void ImageViewerWidget::drawAnnotations(QPainter& painter) const {
    painter.setRenderHint(QPainter::Antialiasing, true);
    for (const Annotation& annotation : annotations_.annotations()) {
        if (annotation.type == AnnotationType::Line) {
            const auto& line = std::get<LineAnnotation>(annotation.data);
            painter.setPen(QPen(QColor(0, 200, 255), 2));
            painter.drawLine(imageToWidget(line.start), imageToWidget(line.end));
        } else if (annotation.type == AnnotationType::Rectangle) {
            const auto& rect = std::get<RectAnnotation>(annotation.data);
            painter.setPen(QPen(QColor(80, 255, 120), 2));
            const QPointF tl = imageToWidget(rect.rect.topLeft());
            const QPointF br = imageToWidget(rect.rect.bottomRight());
            painter.drawRect(QRectF(tl, br).normalized());
        } else if (annotation.type == AnnotationType::Measurement) {
            const auto& m = std::get<MeasurementAnnotation>(annotation.data);
            const QPointF a = imageToWidget(m.start);
            const QPointF b = imageToWidget(m.end);
            painter.setPen(QPen(QColor(255, 90, 90), 2));
            painter.drawLine(a, b);
            painter.setBrush(QColor(255, 90, 90));
            painter.drawEllipse(a, 4, 4);
            painter.drawEllipse(b, 4, 4);
            const QPointF mid = (a + b) * 0.5;
            painter.setPen(QColor(255, 230, 180));
            painter.drawText(mid + QPointF(6, -6),
                             QString("%1 px").arg(m.pixelDistance, 0, 'f', 1));
        }
    }
}

void ImageViewerWidget::wheelEvent(QWheelEvent* event) {
    if (pixmap_.isNull()) {
        return;
    }
    const QPointF before = widgetToImage(event->position());
    if (event->angleDelta().y() > 0) {
        scale_ = std::min(scale_ * 1.15, 20.0);
    } else {
        scale_ = std::max(scale_ / 1.15, 0.05);
    }
    const QPointF afterWidget = imageToWidget(before);
    panOffset_ += event->position() - afterWidget;
    clampPan();
    update();
    event->accept();
}

void ImageViewerWidget::mousePressEvent(QMouseEvent* event) {
    if (pixmap_.isNull()) {
        return;
    }

    if (event->button() == Qt::MiddleButton ||
        (event->button() == Qt::LeftButton && toolMode_ == ViewerToolMode::Pan)) {
        panning_ = true;
        lastMousePos_ = event->pos();
        setCursor(Qt::ClosedHandCursor);
        return;
    }

    if (event->button() != Qt::LeftButton) {
        return;
    }

    const QPointF imagePos = widgetToImage(event->position());
    if (imagePos.x() < 0 || imagePos.y() < 0 ||
        imagePos.x() >= image_.cols || imagePos.y() >= image_.rows) {
        return;
    }

    if (toolMode_ == ViewerToolMode::DrawLine || toolMode_ == ViewerToolMode::DrawRectangle) {
        drawing_ = true;
        drawStartImage_ = imagePos;
        drawCurrentImage_ = imagePos;
        update();
        return;
    }

    if (toolMode_ == ViewerToolMode::Measure) {
        if (measureClickCount_ == 0) {
            measureFirstPoint_ = imagePos;
            measureClickCount_ = 1;
            emit statusMessage(tr("Measurement: click the second point."));
            update();
        } else {
            MeasurementAnnotation measurement;
            measurement.start = measureFirstPoint_;
            measurement.end = imagePos;
            const double dx = measurement.end.x() - measurement.start.x();
            const double dy = measurement.end.y() - measurement.start.y();
            measurement.pixelDistance = std::sqrt(dx * dx + dy * dy);

            Annotation annotation;
            annotation.type = AnnotationType::Measurement;
            annotation.data = measurement;
            annotations_.add(annotation);

            measureClickCount_ = 0;
            emit statusMessage(tr("Distance: %1 pixels").arg(measurement.pixelDistance, 0, 'f', 2));
            update();
        }
    }
}

void ImageViewerWidget::mouseMoveEvent(QMouseEvent* event) {
    if (panning_) {
        const QPoint delta = event->pos() - lastMousePos_;
        panOffset_ += delta;
        lastMousePos_ = event->pos();
        clampPan();
        update();
        return;
    }

    if (drawing_) {
        drawCurrentImage_ = widgetToImage(event->position());
        update();
    }
}

void ImageViewerWidget::mouseReleaseEvent(QMouseEvent* event) {
    if (panning_ && (event->button() == Qt::MiddleButton || event->button() == Qt::LeftButton)) {
        panning_ = false;
        unsetCursor();
        return;
    }

    if (!drawing_ || event->button() != Qt::LeftButton) {
        return;
    }

    drawing_ = false;
    drawCurrentImage_ = widgetToImage(event->position());

    if (toolMode_ == ViewerToolMode::DrawLine) {
        LineAnnotation line{drawStartImage_, drawCurrentImage_};
        Annotation annotation;
        annotation.type = AnnotationType::Line;
        annotation.data = line;
        annotations_.add(annotation);
        emit statusMessage(tr("Line annotation added."));
    } else if (toolMode_ == ViewerToolMode::DrawRectangle) {
        RectAnnotation rect{QRectF(drawStartImage_, drawCurrentImage_).normalized()};
        Annotation annotation;
        annotation.type = AnnotationType::Rectangle;
        annotation.data = rect;
        annotations_.add(annotation);
        emit statusMessage(tr("Rectangle annotation added."));
    }
    update();
}

void ImageViewerWidget::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    if (!pixmap_.isNull() && fitPending_) {
        fitToWindow();
    }
}

}  // namespace mit
