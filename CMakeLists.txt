cmake_minimum_required(VERSION 3.20)
project(MedicalImageToolkit VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(OpenCV REQUIRED)

set(APP_SOURCES
    src/main.cpp
    src/app/MainWindow.cpp
    src/core/ImageDocument.cpp
    src/core/ImageProcessor.cpp
    src/core/OperationHistory.cpp
    src/filters/GrayscaleFilter.cpp
    src/filters/GaussianBlurFilter.cpp
    src/filters/MedianFilter.cpp
    src/filters/CannyEdgeFilter.cpp
    src/filters/SobelEdgeFilter.cpp
    src/filters/HistogramEqualizationFilter.cpp
    src/filters/ThresholdFilter.cpp
    src/filters/OtsuThresholdFilter.cpp
    src/filters/KMeansSegmentationFilter.cpp
    src/transforms/RotateTransform.cpp
    src/transforms/ScaleTransform.cpp
    src/transforms/AffineTransform.cpp
    src/ui/ImageViewerWidget.cpp
    src/ui/HistogramWidget.cpp
    src/ui/ControlPanel.cpp
    src/annotations/Annotation.cpp
    src/annotations/AnnotationManager.cpp
    src/utils/OpenCVQtUtils.cpp
    src/utils/ImageIO.cpp
)

add_executable(MedicalImageToolkit ${APP_SOURCES})

target_include_directories(MedicalImageToolkit PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(MedicalImageToolkit PRIVATE
    Qt6::Widgets
    ${OpenCV_LIBS}
)

# Lightweight OpenCV-only test executable (no Qt GUI required)
set(TEST_SOURCES
    tests/test_image_processing.cpp
    src/core/ImageDocument.cpp
    src/core/ImageProcessor.cpp
    src/core/OperationHistory.cpp
    src/filters/GrayscaleFilter.cpp
    src/filters/GaussianBlurFilter.cpp
    src/filters/MedianFilter.cpp
    src/filters/CannyEdgeFilter.cpp
    src/filters/SobelEdgeFilter.cpp
    src/filters/HistogramEqualizationFilter.cpp
    src/filters/ThresholdFilter.cpp
    src/filters/OtsuThresholdFilter.cpp
    src/filters/KMeansSegmentationFilter.cpp
    src/transforms/RotateTransform.cpp
    src/transforms/ScaleTransform.cpp
    src/transforms/AffineTransform.cpp
    src/utils/ImageIO.cpp
)

add_executable(test_image_processing ${TEST_SOURCES})

target_include_directories(test_image_processing PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(test_image_processing PRIVATE
    ${OpenCV_LIBS}
)

target_compile_definitions(test_image_processing PRIVATE
    TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/data"
)

enable_testing()
add_test(NAME ImageProcessingTests COMMAND test_image_processing)
