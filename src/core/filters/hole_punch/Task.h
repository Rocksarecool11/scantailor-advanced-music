// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>,  4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#ifndef SCANTAILOR_HOLEPUNCH_TASK_H_
#define SCANTAILOR_HOLEPUNCH_TASK_H_

#include <FilterData.h>
#include <memory>
#include "FilterResult.h"
#include "NonCopyable.h"
#include "PageId.h"
#include "Dpi.h"

class TaskStatus;
class QImage;
class DebugImages;

namespace imageproc {
class BinaryImage;
}

namespace select_content {
class Task;
}

namespace hole_punch {

class Filter;
class Settings;

class Task {
  DECLARE_NON_COPYABLE(Task)

 public:
  Task(std::shared_ptr<Filter> filter,
       std::shared_ptr<Settings> settings,
       std::shared_ptr<select_content::Task> nextTask,
       const PageId& pageId,
       bool batchProcessing,
       bool debug);

  virtual ~Task();

  FilterResultPtr process(const TaskStatus& status, FilterData data);

 private:
  class UiUpdater;

  // ── DPI-aware threshold helpers ─────────────────────────

  // Convert a physical measurement in inches to pixels at the current DPI
  // Example: inchesToPixels(0.25f) at 300 DPI = 75 pixels
  int inchesToPixels(float inches) const;

  // Returns the minimum pixel diameter to be considered a hole punch
  // Based on 0.20 inches physical size
  int minHolePunchDiameter() const { return inchesToPixels(0.20f); }

  // Returns the maximum pixel diameter to be considered a hole punch
  // Based on 0.35 inches physical size (allows for worn/damaged punches)
  int maxHolePunchDiameter() const { return inchesToPixels(0.35f); }

  // Returns pixel distance from edge to still count as "near edge"
  // Based on 0.60 inches physical margin
  int edgeThresholdPixels() const { return inchesToPixels(0.60f); }
  // ── Core detection helpers ──────────────────────────────

  // Returns true if the component is large enough to be a hole punch
  bool isLargeEnough(const QRect& boundingBox) const;

  // Returns ratio of black pixels to bounding box area (0.0 - 1.0)
  float fillRatio(const imageproc::BinaryImage& img, const QRect& bbox) const;

  // Returns circularity score (0.0 - 1.0), 1.0 = perfect circle
  float circularity(const QRect& bbox, int blackPixelCount) const;

  // Returns true if bbox touches left or right page edge
  bool isNearPageEdge(const QRect& bbox, int imageWidth) const;

  // Fills the given region with white in the image
  void eraseRegion(imageproc::BinaryImage& img, const QRect& bbox) const;

  // ── Member variables ────────────────────────────────────
  std::shared_ptr<Filter> m_filter;
  std::shared_ptr<Settings> m_settings;
  std::shared_ptr<select_content::Task> m_nextTask;
  std::unique_ptr<DebugImages> m_dbg;
  PageId m_pageId;
  bool m_batchProcessing;
  Dpi m_dpi;
};

}  // namespace hole_punch

#endif  // ifndef SCANTAILOR_HOLEPUNCH_TASK_H_
