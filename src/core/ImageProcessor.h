#pragma once

#include "core/ImageDocument.h"
#include "core/OperationHistory.h"
#include "filters/ImageFilter.h"
#include "transforms/ImageTransform.h"

#include <string>

namespace mit {

/**
 * Applies filters/transforms to the document current image and records history.
 * All OpenCV algorithm entry points used by the UI go through this class.
 */
class ImageProcessor {
public:
    ImageProcessor(ImageDocument& document, OperationHistory& history);

    bool applyFilter(ImageFilter& filter, std::string* error = nullptr);
    bool applyTransform(ImageTransform& transform, std::string* error = nullptr);
    void resetToOriginal();
    void clearHistory();

    /**
     * Undo the last operation by replaying remaining history from the original.
     * Returns false if there is nothing to undo or a stored op cannot be replayed.
     */
    bool undoLast(std::string* error = nullptr);

    ImageDocument& document() { return document_; }
    OperationHistory& history() { return history_; }

private:
    bool validateInput(std::string* error) const;

    ImageDocument& document_;
    OperationHistory& history_;
};

}  // namespace mit
