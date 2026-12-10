# ScanTailor Advanced (Music & PDF Edition)

The ScanTailor version that merges the features of the ScanTailor Featured, ScanTailor Enhanced, and ScanTailor Advanced versions, bringing dedicated tools for sheet music processing, automated hole punch removal, and native PDF workflows.

---

## Contents
- [Description](#description)
- [New Features in this Fork](#new-features-in-this-fork)
  - [Hole Punch Removal Stage](#hole-punch-removal-stage)
  - [Native PDF Import with Custom DPI](#native-pdf-import-with-custom-dpi)
  - [Direct Multi-Page PDF Export](#direct-multi-page-pdf-export)
  - [Music Score Preprocessing & Layout](#music-score-preprocessing--layout)
- [ScanTailor Advanced Features](#scantailor-advanced-features)
- [ScanTailor Featured Features](#scantailor-featured-features)
- [ScanTailor Enhanced Features](#scantailor-enhanced-features)
- [ScanTailor Universal Features](#scantailor-universal-features)
- [Building & Installation](#building--installation)

---

## Description

**ScanTailor** is an interactive post-processing tool for scanned pages and sheet music scores. It performs operations such as:
- Page splitting (spread to single pages)
- Deskewing and orientation correction
- **Hole punch removal and margin cleanup**
- Content selection and system box isolation
- Margins and alignment
- Output binarization, despeckling, and layer splitting

You give it raw scans or PDFs, and you get pristine, aligned, ready-to-print images or consolidated PDF documents.

---

## New Features in this Fork

### Hole Punch Removal Stage
A dedicated processing stage placed directly after **Deskew** and before **Select Content** (`Fix Orientation` → `Page Split` → `Deskew` → `Hole Punch` → `Select Content` → `Page Layout` → `Output`).

- **DPI-Aware Geometry Engine**: Uses physical measurement equations (inches-to-pixels) based on image DPI to detect standard binder punch diameters regardless of input scan resolution.
- **Dual-Mode Processing**:
  - **Auto Mode**: Automatically identifies and erases circular punch marks in marginal and boundary areas.
  - **Manual Mode**: Overlays interactive bounding boxes on detected candidates, allowing users to verify, confirm, or keep individual punches before erasing.
- **Sensitivity Slider**: Fine-tune detection thresholds between cautious ($0.0$) and aggressive ($1.0$) detection.
- **Batch Application**: Apply settings across all pages, page plus followers, or alternating selected pages using the integrated `ApplyDialog`.

### Native PDF Import with Custom DPI
- Open `.pdf` files directly through the project creation and file insertion dialogs without needing external rasterization tools.
- Powered by `Poppler-Qt5` for fast, vector-accurate image rendering.
- Configurable import resolution (defaults to 300 DPI, with full support for 400 and 600 DPI high-resolution sheet music scans).

### Direct Multi-Page PDF Export
- Export processed scores as a single, multi-page PDF document directly from the Output stage or File menu.
- Powered by `QPdfWriter` and `PdfExportSession` with strict, deterministic page ordering based on your project thumbnail sequence.
- Retains individual high-resolution bitonal/grayscale outputs while packaging clean publication files.

### Music Score Preprocessing & Layout
- Tailored content detection routines designed to preserve thin staff lines, isolated clefs, and ledger lines without clipping.
- Automated white-space boundary handling to prepare multi-system music scores for equidistant vertical alignment.

---

## ScanTailor Advanced Features

- **Light and Dark Color Schemes**: Toggle interface themes directly in the settings menu.
- **Multi-Threading Support for Batch Processing**: Significantly increases processing throughput by utilizing all available CPU cores.
- **Full Control Over Output Settings**: Individual controls for margin filling, illumination normalization, and Savitzky-Golay / morphological smoothing in any color mode.
- **Advanced Tiff Compression**:
  - B&W: None, LZW, Deflate, CCITT G4.
  - Color: None, LZW, Deflate, JPEG.
- **Adaptive Binarization**: Integrated Sauvola and Wolf binarization algorithms for uneven lighting and aged manuscripts.
- **Splitting Output & Original Background**:
  - Split scans into foreground (text/notes) and background (illustrations/textures) layers.
  - Preserve original background layers in high-contrast or inverted color schemes.
- **Measurement Units System**: Seamlessly switch between pixels, millimetres, centimetres, and inches throughout all coordinate and margin inputs.
- **Collapsible Filter Options**: Expand and collapse sidebar option panels to maximize screen real estate.
- **Auto Adjusting Content Area**: Double-click on page content to snap the content rectangle directly to bounding elements.
- **Guides**: Create horizontal and vertical alignment guides with snapping support for margin consistency.

---

## ScanTailor Featured Features

- **Marginal Dewarping**: Automatic dewarping mode tailored for curved book scans on dark backgrounds.
- **Line Vertical Dragging**: Move horizontal dewarping mesh lines uniformly by holding `Ctrl` while dragging anchor points.
- **Square Picture Zones**: Create and modify orthogonal rectangular picture zones by holding `Ctrl`.
- **Auto-Save Project**: Background project saving during active sessions and batch execution.

---

## ScanTailor Enhanced Features

- **Auto Margins**: Automatically align page contents (top, bottom, or center) across variable scan spreads.
- **Page Detect**: Intelligently detect page boundaries against black borders or preserve original layouts.
- **Deviation Highlighting**: Visual indicators on thumbnails for pages with extreme skew or non-standard dimensions.
- **Picture Shape Selection**: Toggle between freeform polygonal and rectangular bounding zones for mixed-mode pages.
- **Multi-Column Thumbnails**: Undock and expand thumbnail views across multiple columns for fast proofing.

---

## ScanTailor Universal Features

- Scaling thumbnails dynamically via `Alt + Mouse Wheel`.
- Improved multi-column page sequence navigation and shortcut bindings.
- Extended keyboard shortcuts (`Shift + PgUp` / `Shift + PgDown` for selected page hopping; `Ctrl + G` for direct page jumps).

---

## Building & Installation

### Dependencies (Ubuntu / Linux Mint / Debian)

```bash
sudo apt update
sudo apt install \
  build-essential \
  cmake \
  git \
  libboost-dev \
  libjpeg-dev \
  libopenjp2-7-dev \
  libpng-dev \
  libpoppler-qt5-dev \
  libqt5opengl5-dev \
  libqt5svg5-dev \
  libqt5xml5 \
  libtiff-dev \
  libzstd-dev \
  qtbase5-dev \
  qttools5-dev
