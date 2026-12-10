// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#include "Task.h"

#include <BinaryImage.h>
#include <ConnCompEraser.h>
#include <RasterOp.h>
#include <algorithm>
#include <QPainter>
#include <QPen>
#include <cmath>
#include <utility>

#include "BasicImageView.h"
#include "DebugImagesImpl.h"
#include "Dpi.h"
#include "Filter.h"
#include "FilterData.h"
#include "FilterUiInterface.h"
#include "ImagePresentation.h"
#include "OptionsWidget.h"
#include "Settings.h"
#include "TaskStatus.h"
#include "filters/select_content/Task.h"

namespace hole_punch {
using namespace imageproc;

/*============================ Task::UiUpdater ==========================*/

class Task::UiUpdater : public FilterResult {
 public:
  UiUpdater(std::shared_ptr<Filter> filter,
            std::unique_ptr<DebugImages> dbgImg,
            const QImage& image,
            const PageId& pageId,
            const ImageTransformation& xform,
            const OptionsWidget::UiData& uiData,
            bool batchProcessing)
      : m_filter(std::move(filter)),
        m_dbg(std::move(dbgImg)),
        m_image(image),
        m_downscaledImage(ImageViewBase::createDownscaledImage(image)),
        m_pageId(pageId),
        m_xform(xform),
        m_uiData(uiData),
        m_batchProcessing(batchProcessing) {}

  void updateUI(FilterUiInterface* ui) override {
    ui->invalidateThumbnail(m_pageId);

    if (m_batchProcessing) {
      return;
    }

    OptionsWidget* const optWidget = m_filter->optionsWidget();
    optWidget->postUpdateUI (m_uiData);
    ui->setOptionsWidget(optWidget, ui->KEEP_OWNERSHIP);

    auto* view = new BasicImageView(m_image, m_downscaledImage);
    view->updateTransform(ImagePresentation(m_xform.transform(), m_xform.resultingPreCropArea()));
    ui->setImageWidget(view, ui->TRANSFER_OWNERSHIP, m_dbg.get());
  }

  std::shared_ptr<AbstractFilter> filter() override { return m_filter; }

 private:
  std::shared_ptr<Filter> m_filter;
  std::unique_ptr<DebugImages> m_dbg;
  QImage m_image;
  QImage m_downscaledImage;
  PageId m_pageId;
  ImageTransformation m_xform;
  OptionsWidget::UiData m_uiData;
  bool m_batchProcessing;
};

/*================================ Task =================================*/

Task::Task(std::shared_ptr<Filter> filter,
           std::shared_ptr<Settings> settings,
           std::shared_ptr<select_content::Task> nextTask,
           const PageId& pageId,
           const bool batchProcessing,
           const bool debug)
    : m_filter(std::move(filter)),
      m_settings(std::move(settings)),
      m_nextTask(std::move(nextTask)),
      m_pageId(pageId),
      m_batchProcessing(batchProcessing) {
  if (debug) {
    m_dbg = std::make_unique<DebugImagesImpl>();
  }
}

Task::~Task() = default;

int Task::inchesToPixels(float inches) const {
  return static_cast<int>(std::round(inches * m_dpi.horizontal()));
}

bool Task::isLargeEnough(const QRect& bbox) const {
  int minDim = minHolePunchDiameter();
  int maxDim = maxHolePunchDiameter();
  return bbox.width() >= minDim && bbox.height() >= minDim &&
         bbox.width() <= maxDim && bbox.height() <= maxDim;
}

float Task::fillRatio(const BinaryImage& img, const QRect& bbox) const {
  const int totalArea = bbox.width() * bbox.height();
  if (totalArea <= 0) {
    return 0.0f;
  }
  return static_cast<float>(img.countBlackPixels(bbox)) / static_cast<float>(totalArea);
}

float Task::circularity(const QRect& bbox, int blackPixelCount) const {
  // Approximate perimeter as bounding box perimeter or circle perimeter
  float radius = (bbox.width() + bbox.height()) / 4.0f;
  float perimeter = 2.0f * 3.14159265f * radius;
  if (perimeter <= 0.0f) return 0.0f;

  return (4.0f * 3.14159265f * blackPixelCount) / (perimeter * perimeter);
}

bool Task::isNearPageEdge(const QRect& bbox, int imageWidth) const {
  int edgeMargin = edgeThresholdPixels();
  return (bbox.left() <= edgeMargin) || (bbox.right() >= (imageWidth - edgeMargin));
}

void Task::eraseRegion(BinaryImage& img, const QRect& bbox) const {
  img.fill(bbox, WHITE);
}

FilterResultPtr Task::process(const TaskStatus& status, FilterData data) {
  status.throwIfCancelled();

  m_dpi = data.xform().origDpi();

  const std::unique_ptr<Params> storedParams = m_settings->getPageParams(m_pageId);
  const Params params = storedParams ? *storedParams : Params();
  const bool automaticMode = params.mode() == Mode::AUTO;
  const float fillThreshold = 0.8f - 0.3f * params.sensitivity();
  const float circularityThreshold = 0.9f - 0.3f * params.sensitivity();

  BinaryImage workingImage(data.grayImageBlackOnWhite(), data.bwThresholdBlackOnWhite());
  QImage processedImage;
  std::unique_ptr<QPainter> imagePainter;

  if (m_dbg) {
    m_dbg->add(workingImage, "before_hole_punch_removal");
  }

  ConnCompEraser eraser(workingImage, CONN8);
  std::vector<HolePunchRecord> detectedPunches;
  ConnComp comp;
  while (!(comp = eraser.nextConnComp()).isNull()) {
    status.throwIfCancelled();

    const QRect bbox = comp.rect();
    if (!isLargeEnough(bbox)) {
      continue;
    }

    const float fill = fillRatio(workingImage, bbox);
    if (fill < fillThreshold) {
      continue;
    }

    const float circ = circularity(bbox, comp.pixCount());
    const bool onEdge = isNearPageEdge(bbox, workingImage.width());
    if (circ >= circularityThreshold || onEdge) {
      const auto previousPunch = std::find_if(
          params.detectedPunches().begin(), params.detectedPunches().end(),
          [&bbox](const HolePunchRecord& punch) { return punch.boundingBox == bbox; });
      const bool confirmed
          = automaticMode || (previousPunch != params.detectedPunches().end() && previousPunch->confirmed);
      detectedPunches.emplace_back(bbox, confirmed);
      if (confirmed) {
        if (!imagePainter) {
          processedImage = data.origImage().convertToFormat(QImage::Format_ARGB32);
          imagePainter = std::make_unique<QPainter>(&processedImage);
        }
        eraseRegion(workingImage, bbox);
        imagePainter->fillRect(bbox, data.isBlackOnWhite() ? Qt::white : Qt::black);
      }
    }
  }

  imagePainter.reset();

  if (m_dbg) {
    m_dbg->add(workingImage, "after_hole_punch_removal");
  }

  Params updatedParams(params);
  updatedParams.setDetectedPunches(detectedPunches);
  m_settings->setPageParams(m_pageId, updatedParams);

  status.throwIfCancelled();

  const QImage& outputImage = processedImage.isNull() ? data.origImage() : processedImage;
  const FilterData outputData(data, outputImage);
  if (m_nextTask) {
    return m_nextTask->process(status, outputData);
  } else {
    OptionsWidget::UiData uiData;
    uiData.setMode(params.mode());
    uiData.setSensitivity(params.sensitivity());
    uiData.setDetectedPunches(detectedPunches);

    QImage displayImage(outputImage);
    if (!automaticMode && !detectedPunches.empty()) {
      displayImage = outputImage.convertToFormat(QImage::Format_ARGB32);
      QPainter painter(&displayImage);
      for (const HolePunchRecord& punch : detectedPunches) {
        painter.setPen(QPen(punch.confirmed ? Qt::green : Qt::red, 2));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(punch.boundingBox);
      }
    }

    return std::make_shared<UiUpdater>(m_filter, std::move(m_dbg), displayImage, m_pageId, data.xform(), uiData,
                                       m_batchProcessing);
  }
}

}  // namespace hole_punch
