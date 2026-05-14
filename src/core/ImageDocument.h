#pragma once

#include <opencv2/core.hpp>
#include <string>

namespace mit {

struct ImageMetadata {
    int width = 0;
    int height = 0;
    int channels = 0;
    std::string filePath;
};

/**
 * Owns the original and currently processed image for a review session.
 * MainWindow and viewers observe this state; algorithms never own the document.
 */
class ImageDocument {
public:
    bool load(const std::string& path, std::string* error = nullptr);
    bool save(const std::string& path, std::string* error = nullptr) const;
    void reset();

    bool isEmpty() const;

    const cv::Mat& getOriginal() const { return original_; }
    const cv::Mat& getCurrent() const { return current_; }
    void setCurrent(const cv::Mat& image);

    ImageMetadata metadata() const;
    const std::string& filePath() const { return filePath_; }

private:
    cv::Mat original_;
    cv::Mat current_;
    std::string filePath_;
};

}  // namespace mit
