#pragma once

#include "annotations/Annotation.h"

#include <vector>

namespace mit {

class AnnotationManager {
public:
    void add(const Annotation& annotation);
    void clear();

    const std::vector<Annotation>& annotations() const { return annotations_; }
    bool empty() const { return annotations_.empty(); }

private:
    std::vector<Annotation> annotations_;
};

}  // namespace mit
