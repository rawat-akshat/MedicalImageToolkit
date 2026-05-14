#include "core/OperationHistory.h"

namespace mit {

void OperationHistory::push(const std::string& operationName) {
    if (!operationName.empty()) {
        operations_.push_back(operationName);
    }
}

void OperationHistory::clear() {
    operations_.clear();
}

bool OperationHistory::undoLast() {
    if (operations_.empty()) {
        return false;
    }
    operations_.pop_back();
    return true;
}

}  // namespace mit
