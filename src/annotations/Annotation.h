#pragma once

#include <QPointF>
#include <QRectF>
#include <QString>
#include <variant>

namespace mit {

enum class AnnotationType {
    Line,
    Rectangle,
    Measurement
};

struct LineAnnotation {
    QPointF start;
    QPointF end;
};

struct RectAnnotation {
    QRectF rect;
};

struct MeasurementAnnotation {
    QPointF start;
    QPointF end;
    double pixelDistance = 0.0;
};

using AnnotationData = std::variant<LineAnnotation, RectAnnotation, MeasurementAnnotation>;

struct Annotation {
    AnnotationType type = AnnotationType::Line;
    AnnotationData data;
};

}  // namespace mit
