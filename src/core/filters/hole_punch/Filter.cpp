// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#include "Filter.h"

#include <filters/select_content/CacheDrivenTask.h>
#include <filters/select_content/Task.h>

#include <cmath>
#include <utility>

#include "AbstractRelinker.h"
#include "CacheDrivenTask.h"
#include "FilterUiInterface.h"
#include "OptionsWidget.h"
#include "ProjectReader.h"
#include "ProjectWriter.h"
#include "Task.h"
#include "Thumbnail.h"
#include "IncompleteThumbnail.h"

namespace hole_punch {

Filter::Filter(const PageSelectionAccessor& pageSelectionAccessor)
    : m_settings(std::make_shared<Settings>()) {
  m_optionsWidget.reset(new OptionsWidget(m_settings, pageSelectionAccessor));
}

Filter::~Filter() = default;

QString Filter::getName() const {
  return QCoreApplication::translate("hole_punch::Filter", "Hole Punch Removal");
}

PageView Filter::getView() const {
  return PAGE_VIEW;
}

void Filter::performRelinking(const AbstractRelinker& relinker) {
  m_settings->performRelinking(relinker);
}

void Filter::preUpdateUI(FilterUiInterface* const ui, const PageInfo& pageInfo) {
  m_optionsWidget->preUpdateUI(pageInfo.id());
  ui->setOptionsWidget(m_optionsWidget.get(), ui->KEEP_OWNERSHIP);
}

QDomElement Filter::saveSettings(const ProjectWriter& writer, QDomDocument& doc) const {
  QDomElement filterEl(doc.createElement("hole-punch"));

  writer.enumPages(
      [&](const PageId& pageId, const int numericId) { this->writeParams(doc, filterEl, pageId, numericId); });

  return filterEl;
}

void Filter::loadSettings(const ProjectReader& reader, const QDomElement& filtersEl) {
  m_settings->clear();

  const QDomElement filterEl(filtersEl.namedItem("hole-punch").toElement());
  if (filterEl.isNull()) {
    return;
  }

  const QString pageTagName("page");
  QDomNode node(filterEl.firstChild());
  for (; !node.isNull(); node = node.nextSibling()) {
    if (!node.isElement()) {
      continue;
    }
    if (node.nodeName() != pageTagName) {
      continue;
    }
    const QDomElement el(node.toElement());

    bool ok = true;
    const int id = el.attribute("id").toInt(&ok);
    if (!ok) {
      continue;
    }

    const PageId pageId(reader.pageId(id));
    if (pageId.isNull()) {
      continue;
    }

    const QDomElement paramsEl(el.namedItem("params").toElement());
    if (paramsEl.isNull()) {
      continue;
    }

    // Load mode & sensitivity attributes from XML
    Params params;
    if (paramsEl.hasAttribute("mode")) {
      params.setMode(paramsEl.attribute("mode") == "manual" ? Mode::MANUAL : Mode::AUTO);
    }
    if (paramsEl.hasAttribute("sensitivity")) {
      bool sensitivityOk = false;
      const float sensitivity = paramsEl.attribute("sensitivity").toFloat(&sensitivityOk);
      if (sensitivityOk && std::isfinite(sensitivity)) {
        params.setSensitivity(sensitivity);
      }
    }

    std::vector<HolePunchRecord> detectedPunches;
    for (QDomNode punchNode = paramsEl.firstChild(); !punchNode.isNull(); punchNode = punchNode.nextSibling()) {
      if (!punchNode.isElement() || punchNode.nodeName() != "punch") {
        continue;
      }

      const QDomElement punchEl = punchNode.toElement();
      bool xOk = false;
      bool yOk = false;
      bool widthOk = false;
      bool heightOk = false;
      const int x = punchEl.attribute("x").toInt(&xOk);
      const int y = punchEl.attribute("y").toInt(&yOk);
      const int width = punchEl.attribute("width").toInt(&widthOk);
      const int height = punchEl.attribute("height").toInt(&heightOk);
      const QString confirmedValue = punchEl.attribute("confirmed");
      if (!xOk || !yOk || !widthOk || !heightOk || width <= 0 || height <= 0 ||
          (confirmedValue != "true" && confirmedValue != "false")) {
        continue;
      }
      detectedPunches.emplace_back(QRect(x, y, width, height), confirmedValue == "true");
    }
    params.setDetectedPunches(detectedPunches);
    m_settings->setPageParams(pageId, params);
  }
}

void Filter::loadDefaultSettings(const PageInfo& pageInfo) {
  if (!m_settings->isParamsNull(pageInfo.id())) {
    return;
  }

  // Create standard default params (AUTO mode, 0.5 sensitivity)
  m_settings->setPageParams(pageInfo.id(), Params());
}

OptionsWidget* Filter::optionsWidget() {
  return m_optionsWidget.get();
}

void Filter::writeParams(QDomDocument& doc, QDomElement& filterEl, const PageId& pageId, const int numericId) const {
  const std::unique_ptr<Params> params(m_settings->getPageParams(pageId));
  if (!params) {
    return;
  }

  QDomElement pageEl(doc.createElement("page"));
  pageEl.setAttribute("id", numericId);

  QDomElement paramsEl(doc.createElement("params"));
  paramsEl.setAttribute("mode", params->mode() == Mode::MANUAL ? "manual" : "auto");
  paramsEl.setAttribute("sensitivity", QString::number(params->sensitivity()));
  for (const HolePunchRecord& punch : params->detectedPunches()) {
    QDomElement punchEl(doc.createElement("punch"));
    punchEl.setAttribute("x", punch.boundingBox.x());
    punchEl.setAttribute("y", punch.boundingBox.y());
    punchEl.setAttribute("width", punch.boundingBox.width());
    punchEl.setAttribute("height", punch.boundingBox.height());
    punchEl.setAttribute("confirmed", punch.confirmed ? "true" : "false");
    paramsEl.appendChild(punchEl);
  }
  pageEl.appendChild(paramsEl);

  filterEl.appendChild(pageEl);
}

std::shared_ptr<Task> Filter::createTask(const PageId& pageId,
                                         std::shared_ptr<select_content::Task> nextTask,
                                         const bool batchProcessing,
                                         const bool debug) {
  return std::make_shared<Task>(std::static_pointer_cast<Filter>(shared_from_this()),
                                m_settings,
                                std::move(nextTask),
                                pageId,
                                batchProcessing,
                                debug);
}

std::shared_ptr<CacheDrivenTask> Filter::createCacheDrivenTask(
    std::shared_ptr<select_content::CacheDrivenTask> nextTask) {
  return std::make_shared<CacheDrivenTask>(m_settings, std::move(nextTask));
}

}  // namespace hole_punch
