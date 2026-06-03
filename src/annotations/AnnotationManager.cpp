#include "annotations/AnnotationManager.h"

namespace mit {

void AnnotationManager::add(const Annotation& annotation) {
    annotations_.push_back(annotation);
}

void AnnotationManager::clear() {
    annotations_.clear();
}

}  // namespace mit
