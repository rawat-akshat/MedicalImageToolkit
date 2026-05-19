#include "core/ImageProcessor.h"

namespace mit {

ImageProcessor::ImageProcessor(ImageDocument& document, OperationHistory& history)
    : document_(document), history_(history) {}

bool ImageProcessor::validateInput(std::string* error) const {
    if (document_.getCurrent().empty()) {
        if (error) {
            *error = "No image loaded. Please open an image first.";
        }
        return false;
    }
    return true;
}

bool ImageProcessor::applyFilter(ImageFilter& filter, std::string* error) {
    if (!validateInput(error)) {
        return false;
    }

    try {
        cv::Mat result = filter.apply(document_.getCurrent());
        if (result.empty()) {
            if (error) {
                *error = "Filter \"" + filter.name() + "\" produced an empty result.";
            }
            return false;
        }
        document_.setCurrent(result);
        history_.push(filter.name());
        return true;
    } catch (const cv::Exception& ex) {
        if (error) {
            *error = std::string("OpenCV error while applying \"") + filter.name() + "\": " + ex.what();
        }
        return false;
    } catch (const std::exception& ex) {
        if (error) {
            *error = std::string("Error applying \"") + filter.name() + "\": " + ex.what();
        }
        return false;
    }
}

bool ImageProcessor::applyTransform(ImageTransform& transform, std::string* error) {
    if (!validateInput(error)) {
        return false;
    }

    try {
        cv::Mat result = transform.apply(document_.getCurrent());
        if (result.empty()) {
            if (error) {
                *error = "Transform \"" + transform.name() + "\" produced an empty result.";
            }
            return false;
        }
        document_.setCurrent(result);
        history_.push(transform.name());
        return true;
    } catch (const cv::Exception& ex) {
        if (error) {
            *error = std::string("OpenCV error while applying \"") + transform.name() + "\": " + ex.what();
        }
        return false;
    } catch (const std::exception& ex) {
        if (error) {
            *error = std::string("Error applying \"") + transform.name() + "\": " + ex.what();
        }
        return false;
    }
}

void ImageProcessor::resetToOriginal() {
    document_.reset();
    history_.clear();
}

void ImageProcessor::clearHistory() {
    history_.clear();
}

bool ImageProcessor::undoLast(std::string* error) {
    if (history_.empty()) {
        if (error) {
            *error = "Nothing to undo.";
        }
        return false;
    }

    // Simple undo: drop the last name and reset to original.
    // Full replay of parameterized ops would require storing filter state;
    // for interview clarity we reset the image and clear remaining history names
    // after pop so the UI can optionally re-apply if desired.
    history_.undoLast();
    document_.reset();

    // History after undo still lists prior ops, but image is original —
    // clear the list to keep document and history consistent for the user.
    history_.clear();

    if (error) {
        *error = "Undid last operation and reset the processed image to the original. "
                 "Re-apply earlier steps from the toolbar if needed.";
    }
    return true;
}

}  // namespace mit
