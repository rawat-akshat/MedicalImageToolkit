# C++/Qt Medical Image Viewer and Processing Toolkit

A desktop C++/Qt application for image review and OpenCV-based preprocessing, designed to demonstrate modular C++ architecture, computer vision fundamentals, and medical-style image review workflows.

## Features

- Image loading/saving (JPG, JPEG, PNG, BMP)
- Original vs processed preview (with processed-only toggle)
- Metadata display (path, width, height, channels)
- Operation history with clear / undo-last
- Grayscale conversion
- Gaussian / median filtering
- Canny / Sobel edge detection
- Histogram equalization
- Manual / Otsu thresholding
- K-means segmentation
- Rotate / scale / affine transforms
- Zoom / pan / fit-to-window
- Line / rectangle annotations
- Pixel-distance measurement
- Grayscale histogram panel

## Architecture

```
src/
  app/           MainWindow — UI coordination only
  core/          ImageDocument, ImageProcessor, OperationHistory
  filters/       ImageFilter hierarchy (OpenCV preprocessing)
  transforms/    ImageTransform hierarchy (geometry)
  ui/            ImageViewerWidget, ControlPanel, HistogramWidget
  annotations/   Overlay models + AnnotationManager
  utils/         OpenCVQtUtils, ImageIO
```

### Key components

| Component | Responsibility |
|-----------|----------------|
| **ImageDocument** | Owns original + current `cv::Mat`, file path, and metadata; load/save/reset |
| **ImageProcessor** | Applies filters/transforms, validates empty inputs, updates the document, pushes history |
| **ImageFilter** | Abstract base for preprocessing ops (`apply`, `name`) |
| **ImageTransform** | Abstract base for geometric ops (`apply`, `name`) |
| **ImageViewerWidget** | Display, zoom/pan/fit, annotation and measurement overlays |
| **AnnotationManager** | In-memory line/rectangle/measurement overlays |
| **OperationHistory** | Ordered list of applied operation names |
| **OpenCVQtUtils** | BGR/RGB/grayscale `cv::Mat` ↔ `QImage` conversion |

`MainWindow` builds the Widgets UI and connects signals to `ImageProcessor`. Algorithm-heavy OpenCV logic lives in filter/transform classes, not in the window.

## Dependencies

- C++17
- Qt 6 (Widgets)
- OpenCV 4
- CMake 3.20+

### macOS (Homebrew example)

```bash
brew install qt@6 opencv cmake
```

Ensure CMake can find Qt 6, for example:

```bash
export CMAKE_PREFIX_PATH="$(brew --prefix qt@6)"
```

## Build

```bash
mkdir build
cd build
cmake ..
cmake --build .
./MedicalImageToolkit
```

Run the lightweight processing tests:

```bash
./test_image_processing
```

Or via CTest:

```bash
ctest --output-on-failure
```

## Usage

1. **Load image** — File → Open (or toolbar workflow) and select JPG/PNG/BMP.
2. **Inspect** — Review original vs processed side by side; toggle processed-only for a larger view.
3. **Apply filter / transform** — Adjust parameters in the left control panel and click Apply.
4. **Review tools** — Use Pan, Line, Rectangle, or Measure on the viewer; Clear Annotations as needed.
5. **Histogram** — After grayscale or equalization, open the histogram dock to inspect intensity distribution.
6. **Save** — File → Save Processed to write the current result.

**Reset** restores the processed image to the original and clears operation history. **Undo Last** resets to the original and clears history (simple, consistent undo for interview-friendly state management).

## Screenshots

Place captures under `docs/screenshots/`:

![Main window](docs/screenshots/main-window.png)

![Edge detection](docs/screenshots/edge-detection.png)

![Measurement tool](docs/screenshots/measurement-tool.png)

## Future improvements

- DICOM support
- 3D image visualization
- GPU acceleration
- Advanced segmentation
- Broader automated UI/test coverage
- Calibration from pixel distance to real-world units

## License

This project is provided for portfolio and educational demonstration purposes.
