# Medical Image Toolkit — Detailed Explanation

This document explains the **MedicalImageToolkit** repository: what it does, which features it provides, how the algorithms work in simple terms, how the code is organized, what each module/file is for, and which technologies it uses.

---

## 1. Project overview

**MedicalImageToolkit** is a desktop C++/Qt application for medical-style image review and OpenCV-based preprocessing. It is built as a portfolio / educational demo of:

- Modular C++ architecture (UI separated from algorithms)
- Computer vision fundamentals (filtering, edges, thresholding, segmentation, geometry)
- Image review workflows (side-by-side compare, annotations, measurements, history)

Code lives under the `mit` namespace. The UI coordinates work; OpenCV logic lives in filter/transform classes, not in the main window.

---

## 2. Tech stack

| Layer | Technology | Role |
|-------|------------|------|
| Language | **C++17** | Application and algorithm code |
| GUI | **Qt 6 (Widgets)** | Desktop window, menus, docks, custom viewers |
| Vision | **OpenCV 4** | Image I/O, filters, transforms, histograms |
| Build | **CMake 3.20+** | Configure targets, Qt AUTOMOC/AUTORCC/AUTOUIC, CTest |
| Tests | Custom lightweight executable + **CTest** | OpenCV-only processing tests (no Qt GUI) |
| Style | Qt **Fusion** style | Set in `main.cpp` for a consistent look |

### Dependencies (from `CMakeLists.txt`)

- `Qt6::Widgets`
- OpenCV libraries (`find_package(OpenCV REQUIRED)`)
- C++17 (`CMAKE_CXX_STANDARD 17`)

### Build outputs

| Target | Purpose |
|--------|---------|
| `MedicalImageToolkit` | Full GUI application |
| `test_image_processing` | Headless processing / I/O tests |

Typical build:

```bash
mkdir build && cd build
cmake ..
cmake --build .
./MedicalImageToolkit
./test_image_processing   # or: ctest --output-on-failure
```

On macOS with Homebrew, Qt 6 and OpenCV are commonly installed via `brew install qt@6 opencv cmake`, with `CMAKE_PREFIX_PATH` pointed at Qt.

---

## 3. Features

### Image I/O and session state

- Load / save common raster formats: **JPG, JPEG, PNG, BMP**
- Keep **original** and **current (processed)** images in one document
- Show **metadata**: path, width, height, channels
- **Reset** processed image back to original and clear history
- **Undo last** (simple model: reset to original and clear history for consistent state)

### Review / visualization

- Dual preview: **original vs processed**
- Toggle **processed-only** for a larger single view
- **Zoom in / out**, **pan**, **fit to window**
- Grayscale **histogram** dock (intensity distribution)

### Preprocessing filters (OpenCV)

| Feature | Parameters (UI) | Notes |
|---------|-----------------|-------|
| Grayscale | — | BGR → single channel |
| Gaussian blur | Kernel size | Smoothing / noise reduction |
| Median filter | Kernel size | Salt-and-pepper style denoising |
| Canny edges | Low / high thresholds | Edge map |
| Sobel edges | — | Gradient-based edges |
| Histogram equalization | — | Contrast stretch on grayscale |
| Manual threshold | Threshold value | Binary threshold |
| Otsu threshold | — | Automatic threshold |
| K-means segmentation | Cluster count `k` | Color / intensity clustering |

### Geometric transforms

| Feature | Parameters | Notes |
|---------|------------|-------|
| Rotate | Angle (degrees) | 2D rotation |
| Scale | Scale factor | Resize |
| Affine | Demo 2×3 matrix preset | Shear + translation style demo |

### Annotations and measurement

- Draw **line** overlays
- Draw **rectangle** overlays
- **Pixel-distance** measurement between two points
- Clear annotations on the viewer

### Operation history

- Ordered list of applied operation names
- Clear history / undo-last from the control panel

---

## 4. Algorithms explained in simple terms

This section explains every image-processing algorithm in the toolkit in plain language: what problem it solves, the intuition, and what OpenCV call / code path is used.

Think of a digital image as a grid of pixels. Color images usually have 3 channels (Blue, Green, Red in OpenCV’s `cv::Mat`). Many algorithms first convert to grayscale (one brightness value per pixel from 0 = black to 255 = white).

---

### 4.1 Color and intensity basics

#### Grayscale conversion (`GrayscaleFilter`)

**In simple terms:** Turns a color photo into a black-and-white brightness map.

**Why it matters:** Many medical / CV steps (edges, thresholds, histograms) care about intensity, not color. Grayscale also reduces data from 3 channels to 1.

**How it works here:** Uses `cv::cvtColor` with `COLOR_BGR2GRAY` (or `BGRA2GRAY`). Each pixel becomes a weighted mix of its color channels that roughly matches human brightness perception.

**Typical use:** First step before thresholding, edges, or looking at the histogram.

---

#### Intensity histogram (`HistogramWidget`)

**In simple terms:** A bar chart answering: “How many pixels are this dark / this bright?”

**Why it matters:** Shows whether an image is too dark, too bright, low-contrast (all bars bunched in the middle), or well spread.

**How it works here:** Converts to gray if needed, then counts pixels into 256 bins (0–255) and draws bars. Not a filter that changes the image — it only visualizes the current processed image.

---

#### Histogram equalization (`HistogramEqualizationFilter`)

**In simple terms:** Stretches the brightness range so dark and bright regions use more of the 0–255 scale — like automatically boosting contrast.

**Why it matters:** Flat or hazy images (common in some scans / photos) become easier to see. Structures that were “gray on gray” stand out more.

**How it works here:** Converts to grayscale, then `cv::equalizeHist`. It remaps intensities so the cumulative distribution of brightness becomes more uniform.

**Caveat:** Can also amplify noise. Best when the image looks washed out.

---

### 4.2 Smoothing / noise reduction

#### Gaussian blur (`GaussianBlurFilter`)

**In simple terms:** Softens the image by averaging each pixel with its neighbors, giving more weight to closer neighbors (a “bell curve” / Gaussian weight).

**Why it matters:** Reduces fine noise and small texture so later steps (especially Canny) are more stable. Looks like a gentle out-of-focus blur.

**How it works here:** `cv::GaussianBlur` with an odd kernel size (e.g. 3, 5, 7). Larger kernel = stronger blur.

**Typical use:** Denoise lightly before edge detection.

---

#### Median filter (`MedianFilter`)

**In simple terms:** Replaces each pixel with the **median** (middle value) of its neighborhood instead of the average.

**Why it matters:** Excellent against “salt and pepper” noise (random black/white speckles). Unlike Gaussian blur, a single extreme speck usually does not pull the result, so edges stay sharper.

**How it works here:** `cv::medianBlur` with an odd kernel size.

**Typical use:** Clean speckled images while keeping boundaries clearer than Gaussian blur.

---

### 4.3 Edge detection

Edges are places where brightness changes quickly — often object boundaries, tissue interfaces, or instrument outlines.

#### Sobel edges (`SobelEdgeFilter`)

**In simple terms:** Measures how fast brightness changes left–right and up–down, then shows a map of “how edgy” each pixel is.

**Why it matters:** Quick gradient-based edge view. Strong edges look bright; flat regions look dark.

**How it works here:**

1. Convert to grayscale.
2. `cv::Sobel` for horizontal gradient (`dx`) and vertical gradient (`dy`).
3. Take absolute values and blend them (`addWeighted` 50/50) into a magnitude image.

**Output:** A grayscale edge-strength image (not a thin binary outline).

---

#### Canny edges (`CannyEdgeFilter`)

**In simple terms:** Finds clean, thin edge outlines — the classic “line drawing” of an image.

**Why it matters:** More refined than Sobel: it thins edges, suppresses weak noise edges, and links strong ones. Very common in CV pipelines.

**How it works here (OpenCV’s Canny pipeline, simplified):**

1. Convert to grayscale (internally Canny also smooths).
2. Compute gradients and keep the strongest direction at each pixel (non-maximum suppression → thin edges).
3. Use two thresholds (**low** and **high**):
   - Strong edges (above high) are kept.
   - Weak edges (between low and high) are kept only if connected to a strong edge.
   - Below low are discarded.

**Parameters:** Raising thresholds → fewer, stronger edges. Lowering → more detail (and more noise).

**Output:** Usually a binary-looking single-channel edge map.

---

### 4.4 Thresholding (turning gray into black & white)

Thresholding answers: “Is this pixel bright enough to count as foreground?”

#### Manual threshold (`ThresholdFilter`)

**In simple terms:** You pick a cutoff (e.g. 128). Pixels brighter than that become white; darker become black.

**Why it matters:** Simple way to separate bright structures from a dark background (or the reverse, depending on the image).

**How it works here:** Grayscale → `cv::threshold` with `THRESH_BINARY` and your value.

**When it works well:** When the object and background have clearly different brightness and you can tune the slider by eye.

---

#### Otsu threshold (`OtsuThresholdFilter`)

**In simple terms:** Same black/white idea, but the computer **automatically chooses** a good cutoff.

**Why it matters:** Saves guessing. Otsu looks at the histogram and picks a threshold that best splits pixels into two groups (dark vs bright) with low within-group variance.

**How it works here:** Grayscale → `cv::threshold` with `THRESH_BINARY | THRESH_OTSU` (threshold input is ignored; OpenCV computes it).

**When it works well:** Bimodal histograms (two clear peaks: background vs object). Worse when many intensity levels mix without a clear split.

---

### 4.5 Segmentation

#### K-means segmentation (`KMeansSegmentationFilter`)

**In simple terms:** Groups similar-looking pixels into `K` clusters (like sorting crayons into K color piles), then recolors each pixel with its cluster’s average color/intensity.

**Why it matters:** Simplifies the image into a few regions — useful as a crude “segment by appearance” demo (organs vs background, different tissue tones, etc., depending on the image).

**How it works here:**

1. Treat every pixel as a feature vector (its channel values).
2. Run `cv::kmeans` with `K` clusters (clamped between 2 and 10), using K-means++ initialization.
3. Replace each pixel with its cluster center.
4. Reshape back to the original image size/channels.

**Parameter `K`:** More clusters → more detail / more region types. Fewer → coarser posterized look.

**Note:** This clusters in **color/intensity space**, not with spatial smoothness constraints (neighboring pixels can get different labels if their colors differ).

---

### 4.6 Geometric transforms

These change *where* pixels go, not mainly their intensity meaning.

#### Rotate (`RotateTransform`)

**In simple terms:** Spins the image around its center by an angle in degrees.

**How it works here:** Builds a 2×3 rotation matrix with `cv::getRotationMatrix2D`, expands the canvas so corners are not clipped, then `cv::warpAffine` with linear interpolation.

**Typical use:** Correct orientation for review, or demo geometric preprocessing.

---

#### Scale (`ScaleTransform`)

**In simple terms:** Makes the image larger or smaller by a factor (e.g. 0.5 = half size, 2.0 = double).

**How it works here:** `cv::resize` with the same factor on width and height. Uses `INTER_AREA` when shrinking (better for downsampling) and `INTER_LINEAR` when enlarging.

**Typical use:** Resize for display pipelines or normalize scale before further processing.

---

#### Affine transform (`AffineTransform`)

**In simple terms:** A flexible 2D warp that can mix **rotation, scale, shear (slant), and translation (shift)** in one matrix — like sliding, stretching, and tilting on a flat sheet of paper (parallel lines stay parallel).

**How it works here:** Applies a 2×3 matrix via `cv::warpAffine`. The default preset is a mild horizontal shear:

```
[[1.0, 0.3, 0.0],
 [0.0, 1.0, 0.0]]
```

so the image leans sideways as a demo.

**Typical use:** Demonstrate registration-style geometry; real medical registration would use carefully estimated matrices, not a fixed preset.

---

### 4.7 Supporting / non-filter “algorithms”

These are not classic CV papers, but they are important computational pieces in the app.

| Piece | Simple explanation |
|-------|--------------------|
| **Image load/save (`ImageIO`)** | Read/write JPG/PNG/BMP with OpenCV; reject unsupported extensions; normalize some channel layouts to BGR. |
| **Mat ↔ QImage (`OpenCVQtUtils`)** | Convert OpenCV’s BGR/gray buffers into Qt images for screen display (and back if needed). |
| **Zoom / pan / fit (`ImageViewerWidget`)** | Scale and offset how the pixmap is drawn; map mouse coords between widget and image space. |
| **Pixel distance measure** | User clicks two points; distance = √((x₂−x₁)² + (y₂−y₁)²) in **pixels** (not mm unless calibrated). |
| **Operation history / undo** | Store names of applied ops; undo resets the processed image to the original and clears the list (simple, consistent state). |

---

### 4.8 Quick “when should I use what?” guide

| Goal | Start with |
|------|------------|
| Inspect brightness / contrast | Histogram (+ optional equalization) |
| Reduce soft noise | Gaussian blur |
| Remove speckles | Median filter |
| See rough edges | Sobel |
| Clean edge outlines | Canny (often after light blur) |
| Separate bright vs dark by hand | Manual threshold |
| Auto black/white split | Otsu |
| Simplify into a few regions | K-means (`K` = 2–5 is a good start) |
| Fix orientation / size / slant demo | Rotate / Scale / Affine |

**Common pipeline example:** Open → Grayscale → (Median or Gaussian) → Canny → inspect edges beside the original.

---

### 4.9 Algorithm → code map

| Algorithm | Class | Main OpenCV / logic |
|-----------|-------|---------------------|
| Grayscale | `GrayscaleFilter` | `cvtColor` |
| Gaussian blur | `GaussianBlurFilter` | `GaussianBlur` |
| Median filter | `MedianFilter` | `medianBlur` |
| Canny | `CannyEdgeFilter` | `Canny` |
| Sobel | `SobelEdgeFilter` | `Sobel` + `convertScaleAbs` + `addWeighted` |
| Histogram equalization | `HistogramEqualizationFilter` | `equalizeHist` |
| Manual threshold | `ThresholdFilter` | `threshold` (`THRESH_BINARY`) |
| Otsu | `OtsuThresholdFilter` | `threshold` (`THRESH_OTSU`) |
| K-means | `KMeansSegmentationFilter` | `kmeans` |
| Rotate | `RotateTransform` | `getRotationMatrix2D` + `warpAffine` |
| Scale | `ScaleTransform` | `resize` |
| Affine | `AffineTransform` | `warpAffine` |
| Histogram display | `HistogramWidget` | Manual 256-bin count + Qt paint |

All filter/transform ops are applied through `ImageProcessor`, which updates `ImageDocument` and records a name in `OperationHistory`.

---

## 5. High-level architecture

```
src/
  main.cpp           Application entry (QApplication + MainWindow)
  app/               MainWindow — UI coordination only
  core/              ImageDocument, ImageProcessor, OperationHistory
  filters/           ImageFilter hierarchy (OpenCV preprocessing)
  transforms/        ImageTransform hierarchy (geometry)
  ui/                ImageViewerWidget, ControlPanel, HistogramWidget
  annotations/       Overlay models + AnnotationManager
  utils/             OpenCVQtUtils, ImageIO

tests/
  test_image_processing.cpp   Headless OpenCV tests
```

### Data / control flow

1. User opens an image → `ImageIO` / `ImageDocument::load` → original + current `cv::Mat`.
2. User adjusts parameters in `ControlPanel` → signals → `MainWindow` slots.
3. `MainWindow` constructs a concrete filter/transform and calls `ImageProcessor`.
4. `ImageProcessor` validates input, runs `apply()`, updates `ImageDocument::current`, pushes a history name.
5. Viewers convert `cv::Mat` → `QImage`/`QPixmap` via `OpenCVQtUtils` and paint overlays from `AnnotationManager`.

### Key component responsibilities

| Component | Responsibility |
|-----------|----------------|
| **MainWindow** | Menus, layout, signal wiring; no heavy OpenCV logic |
| **ImageDocument** | Owns original + current `cv::Mat`, path, metadata |
| **ImageProcessor** | Apply filter/transform, validate, update doc, push history |
| **ImageFilter** | Abstract preprocessing op (`apply`, `name`) |
| **ImageTransform** | Abstract geometric op (`apply`, `name`) |
| **ImageViewerWidget** | Display, zoom/pan/fit, annotation & measure tools |
| **ControlPanel** | Parameter UI + history list; emits requests only |
| **HistogramWidget** | 8-bit grayscale histogram bar chart |
| **AnnotationManager** | In-memory line / rect / measurement overlays |
| **OperationHistory** | List of applied operation name strings |
| **OpenCVQtUtils** | `cv::Mat` ↔ `QImage` (BGR/RGB/grayscale) |
| **ImageIO** | Load/save + extension checks for JPG/PNG/BMP |

---

## 6. Module and file reference

Paths are relative to the repository root. Most modules use a header (`.h`) + implementation (`.cpp`) pair; headers declare the API, cpp files hold OpenCV/Qt logic.

### Root / project files

| File | What it does |
|------|----------------|
| `CMakeLists.txt` | Project definition, finds Qt6 + OpenCV, builds `MedicalImageToolkit` and `test_image_processing`, registers CTest |
| `README.md` | User-facing overview: features, architecture, build, usage |
| `.gitignore` | Ignores build trees, IDE files, Qt moc/uic artifacts, binaries |
| `docs/screenshots/README_PLACEHOLDER.md` | Notes where to put README screenshots (`main-window.png`, etc.) |
| `MedicalImageToolkitExplaantion.md` | This detailed explanation document |

---

### Entry point

| File | What it does |
|------|----------------|
| `src/main.cpp` | Creates `QApplication`, sets app/org name and Fusion style, shows `mit::MainWindow`, runs the event loop |

---

### `src/app/` — application shell

| File | What it does |
|------|----------------|
| `MainWindow.h` / `MainWindow.cpp` | Main `QMainWindow`: builds menus/UI, owns `ImageDocument`, `OperationHistory`, and `ImageProcessor`; dual viewers + control panel + histogram dock; slots for open/save/reset/undo, all filter/transform actions, metadata/history refresh, processed-only toggle |

`MainWindow` is intentionally a coordinator: it connects `ControlPanel` signals to processor calls and refreshes views afterward.

---

### `src/core/` — document and processing pipeline

| File | What it does |
|------|----------------|
| `ImageDocument.h` / `.cpp` | Session image state: load/save/reset; stores `original_` and `current_` `cv::Mat` plus file path; exposes `ImageMetadata` (width, height, channels, path) |
| `ImageProcessor.h` / `.cpp` | Single entry for UI-driven algorithms: `applyFilter` / `applyTransform` with validation and exception handling; `resetToOriginal`, `clearHistory`, `undoLast` (reset + clear history for simple consistency) |
| `OperationHistory.h` / `.cpp` | Ordered `std::vector` of human-readable operation names; `push`, `clear`, `undoLast` |

---

### `src/filters/` — preprocessing (OpenCV)

| File | What it does |
|------|----------------|
| `ImageFilter.h` | Abstract base: `virtual cv::Mat apply(const cv::Mat&)` and `virtual std::string name()` |
| `GrayscaleFilter.h` / `.cpp` | Convert to single-channel gray (`COLOR_BGR2GRAY` / `BGRA2GRAY`) |
| `GaussianBlurFilter.h` / `.cpp` | Gaussian blur with configurable odd kernel size |
| `MedianFilter.h` / `.cpp` | Median blur with configurable kernel size |
| `CannyEdgeFilter.h` / `.cpp` | Grayscale then `cv::Canny` with low/high thresholds |
| `SobelEdgeFilter.h` / `.cpp` | Sobel-based edge magnitude visualization |
| `HistogramEqualizationFilter.h` / `.cpp` | Grayscale then `cv::equalizeHist` |
| `ThresholdFilter.h` / `.cpp` | Grayscale then binary threshold at a user value |
| `OtsuThresholdFilter.h` / `.cpp` | Automatic Otsu binary threshold |
| `KMeansSegmentationFilter.h` / `.cpp` | K-means clustering into `k` segments; same spatial size as input |

All filters take a `cv::Mat` and return a new `cv::Mat`; they do not own the document.

---

### `src/transforms/` — geometry (OpenCV)

| File | What it does |
|------|----------------|
| `ImageTransform.h` | Abstract base: same `apply` / `name` pattern as filters |
| `RotateTransform.h` / `.cpp` | Rotate by angle in degrees |
| `ScaleTransform.h` / `.cpp` | Uniform (or factor-based) scale via OpenCV resize/warp |
| `AffineTransform.h` / `.cpp` | General 2×3 affine matrix `[[a11,a12,tx],[a21,a22,ty]]`; default constructor uses a mild shear+translation demo preset |

---

### `src/ui/` — widgets

| File | What it does |
|------|----------------|
| `ControlPanel.h` / `.cpp` | Left-side panel: spin boxes/sliders for filter/transform params, Apply buttons that emit signals, history list, reset/undo/clear/histogram actions; **does not call OpenCV** |
| `ImageViewerWidget.h` / `.cpp` | Custom canvas: set/clear image, zoom/pan/fit, tool modes (`Pan`, `DrawLine`, `DrawRectangle`, `Measure`), mouse/wheel/paint events, draws annotation overlays, emits status messages |
| `HistogramWidget.h` / `.cpp` | Computes 256-bin grayscale histogram and paints a simple bar chart in a dock |

---

### `src/annotations/` — review overlays

| File | What it does |
|------|----------------|
| `Annotation.h` / `.cpp` | Types: `Line`, `Rectangle`, `Measurement`; data via `std::variant` (`LineAnnotation`, `RectAnnotation`, `MeasurementAnnotation` with pixel distance) |
| `AnnotationManager.h` / `.cpp` | In-memory list of annotations: `add`, `clear`, accessors |

Annotations are UI overlays for review; they are not burned into the saved OpenCV image unless you extend the app to do so.

---

### `src/utils/` — bridging helpers

| File | What it does |
|------|----------------|
| `ImageIO.h` / `.cpp` | Static load/save via `cv::imread` / `cv::imwrite`; validates existence and extensions (`.jpg/.jpeg/.png/.bmp`); normalizes some channel layouts for a consistent BGR workflow |
| `OpenCVQtUtils.h` / `.cpp` | Convert OpenCV mats to Qt images for display (BGR→RGB, gray, etc.) and optional `QImage` → `cv::Mat`; deep-copies so Qt owns a stable buffer |

---

### `tests/` — automated checks

| File | What it does |
|------|----------------|
| `test_image_processing.cpp` | Headless tests: write a synthetic sample under `tests/data`, then verify ImageIO load, grayscale/Canny/Otsu channel counts, rotate non-empty, K-means dimensions, and ImageDocument + ImageProcessor integration |

Linked without Qt Widgets so CI/local runs do not need a display.

---

## 7. Design patterns and conventions

- **Strategy / polymorphism**: filters and transforms share abstract bases; `ImageProcessor` accepts any concrete op.
- **Separation of concerns**: UI emits requests; core applies algorithms; utils bridge OpenCV ↔ Qt.
- **Document ownership**: only `ImageDocument` owns the session mats; algorithms receive inputs and return results.
- **History as names**: history stores readable strings for the UI list, not full command objects (keeps undo simple).
- **Namespace**: all library-style code uses `namespace mit`.

---

## 8. Typical user workflow

1. **File → Open** — load JPG/PNG/BMP.
2. Inspect **original vs processed** (or enable processed-only).
3. Set parameters in the **control panel** and apply a filter/transform.
4. Use viewer tools: **Pan**, **Line**, **Rectangle**, **Measure**.
5. Open the **histogram** dock after grayscale/equalization-style ops.
6. **Save processed** image; use **Reset** / **Undo Last** as needed.

---

## 9. Planned / future improvements (from README)

Not implemented yet, but documented as directions:

- DICOM support
- 3D image visualization
- GPU acceleration
- Advanced segmentation
- Broader automated UI / test coverage
- Calibration from pixel distance to real-world units

---

## 10. Quick file map (all source units)

```
MedicalImageToolkit/
├── CMakeLists.txt
├── README.md
├── MedicalImageToolkitExplaantion.md
├── .gitignore
├── docs/screenshots/README_PLACEHOLDER.md
├── src/
│   ├── main.cpp
│   ├── app/
│   │   ├── MainWindow.h
│   │   └── MainWindow.cpp
│   ├── core/
│   │   ├── ImageDocument.h / .cpp
│   │   ├── ImageProcessor.h / .cpp
│   │   └── OperationHistory.h / .cpp
│   ├── filters/
│   │   ├── ImageFilter.h
│   │   ├── GrayscaleFilter.*
│   │   ├── GaussianBlurFilter.*
│   │   ├── MedianFilter.*
│   │   ├── CannyEdgeFilter.*
│   │   ├── SobelEdgeFilter.*
│   │   ├── HistogramEqualizationFilter.*
│   │   ├── ThresholdFilter.*
│   │   ├── OtsuThresholdFilter.*
│   │   └── KMeansSegmentationFilter.*
│   ├── transforms/
│   │   ├── ImageTransform.h
│   │   ├── RotateTransform.*
│   │   ├── ScaleTransform.*
│   │   └── AffineTransform.*
│   ├── ui/
│   │   ├── ControlPanel.*
│   │   ├── ImageViewerWidget.*
│   │   └── HistogramWidget.*
│   ├── annotations/
│   │   ├── Annotation.*
│   │   └── AnnotationManager.*
│   └── utils/
│       ├── ImageIO.*
│       └── OpenCVQtUtils.*
└── tests/
    └── test_image_processing.cpp
```

---

## 11. Summary

**MedicalImageToolkit** is a C++17 desktop toolkit combining **Qt 6 Widgets** for medical-style image review and **OpenCV 4** for preprocessing and geometry. It implements grayscale conversion, Gaussian/median smoothing, Sobel/Canny edges, histogram equalization, manual/Otsu thresholding, K-means segmentation, and rotate/scale/affine transforms — each explained in plain language in Section 4. The repo is organized into clear modules (`app`, `core`, `filters`, `transforms`, `ui`, `annotations`, `utils`) so UI, document state, and algorithms stay separate. It demonstrates load/compare/process/annotate/measure/save workflows with a lightweight OpenCV test suite and CMake/CTest build integration.
