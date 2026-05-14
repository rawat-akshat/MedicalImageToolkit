#pragma once

#include <string>
#include <vector>

namespace mit {

/**
 * Records the human-readable names of applied filters and transforms.
 */
class OperationHistory {
public:
    void push(const std::string& operationName);
    void clear();
    bool undoLast();

    const std::vector<std::string>& operations() const { return operations_; }
    bool empty() const { return operations_.empty(); }
    std::size_t size() const { return operations_.size(); }

private:
    std::vector<std::string> operations_;
};

}  // namespace mit
