// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#include "OptionsWidget.h"

#include <cmath> 
#include <algorithm>
#include <QButtonGroup>
#include <QListWidget>
#include <QListWidgetItem>
#include <QPushButton>
#include <functional>
#include <utility>

#include "ApplyDialog.h"

namespace hole_punch {

/*============================= OptionsWidget::UiData =============================*/

OptionsWidget::UiData::UiData()
    : m_mode(Mode::AUTO),
      m_sensitivity(0.5f) {}

OptionsWidget::UiData::~UiData() = default;

/*================================= OptionsWidget =================================*/

OptionsWidget::OptionsWidget(std::shared_ptr<Settings> settings,
                             const PageSelectionAccessor& pageSelectionAccessor)
    : m_settings(std::move(settings)),
      m_pageSelectionAccessor(pageSelectionAccessor),
      m_connectionManager(std::bind(&OptionsWidget::setupUiConnections, this)) {
  setupUi(this);

  // Group radio buttons (Auto vs Manual)
  auto* modeGroup = new QButtonGroup(this);
  modeGroup->addButton(autoBtn);
  modeGroup->addButton(manualBtn);

  // Set slider range (0 to 100 integer maps to 0.0f - 1.0f float)
  sensitivitySlider->setRange(0, 100);
  sensitivitySlider->setValue(50);

  setupUiConnections();
}

OptionsWidget::~OptionsWidget() = default;

void OptionsWidget::preUpdateUI(const PageId& pageId) {
  auto block = m_connectionManager.getScopedBlock();
  m_pageId = pageId;

  const std::unique_ptr<Params> params(m_settings->getPageParams(pageId));
  if (params) {
    updateModeIndication(params->mode());
    sensitivitySlider->setValue(sensitivityToSlider(params->sensitivity()));
    updateDetectedPunchesList(params->detectedPunches());
  } else {
    updateModeIndication(Mode::AUTO);
    sensitivitySlider->setValue(50);
    updateDetectedPunchesList({});
  }
}

void OptionsWidget::postUpdateUI(const UiData& uiData) {
  auto block = m_connectionManager.getScopedBlock();
  m_uiData = uiData;

  updateModeIndication(uiData.mode());
  sensitivitySlider->setValue(sensitivityToSlider(uiData.sensitivity()));
  updateDetectedPunchesList(uiData.detectedPunches());
}

void OptionsWidget::modeChanged(const bool autoMode) {
  const Mode newMode = autoMode ? Mode::AUTO : Mode::MANUAL;
  updateModeIndication(newMode);
  commitCurrentParams();
  emit invalidateThumbnail(m_pageId);   
  emit reloadRequested();
}

void OptionsWidget::sensitivitySliderChanged(const int) {
  commitCurrentParams();
  emit invalidateThumbnail(m_pageId);   
  emit reloadRequested();
}

void OptionsWidget::punchConfirmationChanged(QListWidgetItem* const item) {
  if (m_pageId.isNull()) {
    return;
  }

  bool ok = false;
  const int index = item->data(Qt::UserRole).toInt(&ok);
  std::unique_ptr<Params> params(m_settings->getPageParams(m_pageId));
  if (!ok || !params || index < 0 || index >= static_cast<int>(params->detectedPunches().size())) {
    return;
  }

  std::vector<HolePunchRecord> punches(params->detectedPunches());
  punches[static_cast<std::size_t>(index)].confirmed = item->checkState() == Qt::Checked;
  params->setDetectedPunches(punches);
  m_settings->setPageParams(m_pageId, *params);
  emit invalidateThumbnail(m_pageId);   
  emit reloadRequested();
}

void OptionsWidget::appliedTo(const std::set<PageId>& pages) {
  if (pages.empty()) {
    return;
  }

  Params params;
  params.setMode(autoBtn->isChecked() ? Mode::AUTO : Mode::MANUAL);
  params.setSensitivity(sliderToSensitivity(sensitivitySlider->value()));

  m_settings->setMultiplePageParams(pages, params);
  if (pages.size() > 1) {
    emit invalidateAllThumbnails();
  } else {
    emit invalidateThumbnail(*pages.begin());
  }
}

void OptionsWidget::appliedToAllPages(const std::set<PageId>& pages) {
  if (pages.empty()) {
    return;
  }

  Params params;
  params.setMode(autoBtn->isChecked() ? Mode::AUTO : Mode::MANUAL);
  params.setSensitivity(sliderToSensitivity(sensitivitySlider->value()));
  m_settings->setMultiplePageParams(pages, params);
  emit invalidateAllThumbnails();
}

void OptionsWidget::updateModeIndication(const Mode mode) {
  detectedPunchesList->setVisible(mode == Mode::MANUAL);
  if (mode == Mode::AUTO) {
    autoBtn->setChecked(true);
  } else {
    manualBtn->setChecked(true);
  }
}

void OptionsWidget::updateDetectedPunchesList(const std::vector<HolePunchRecord>& punches) {
  detectedPunchesList->clear();
  for (std::size_t index = 0; index < punches.size(); ++index) {
    const HolePunchRecord& punch = punches[index];
    auto* item = new QListWidgetItem(
        tr("Punch at %1, %2 (%3 x %4)")
            .arg(punch.boundingBox.x())
            .arg(punch.boundingBox.y())
            .arg(punch.boundingBox.width())
            .arg(punch.boundingBox.height()),
        detectedPunchesList);
    item->setData(Qt::UserRole, static_cast<int>(index));
    item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
    item->setCheckState(punch.confirmed ? Qt::Checked : Qt::Unchecked);
  }
}

void OptionsWidget::commitCurrentParams() {
  if (m_pageId.isNull()) {
    return;
  }

  Params params;
  params.setMode(autoBtn->isChecked() ? Mode::AUTO : Mode::MANUAL);
  params.setSensitivity(sliderToSensitivity(sensitivitySlider->value()));

  m_settings->setPageParams(m_pageId, params);
}

void OptionsWidget::setupUiConnections() {
  m_connectionManager.addConnection(
      connect(autoBtn, &QPushButton::toggled, this, &OptionsWidget::modeChanged));
  m_connectionManager.addConnection(
      connect(sensitivitySlider, &QSlider::valueChanged, this, &OptionsWidget::sensitivitySliderChanged));
  m_connectionManager.addConnection(
      connect(detectedPunchesList, &QListWidget::itemChanged, this, &OptionsWidget::punchConfirmationChanged));


  // Apply To... button connection
  m_connectionManager.addConnection(
      connect(applyToBtn, &QPushButton::clicked, [this]() {
        auto* dialog = new ApplyDialog(this, m_pageId, m_pageSelectionAccessor);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        dialog->setWindowTitle(tr("Apply Hole Punch Settings"));
        connect(dialog, &ApplyDialog::appliedTo, this, &OptionsWidget::appliedTo);
        connect(dialog, &ApplyDialog::appliedToAllPages, this, &OptionsWidget::appliedToAllPages);
        dialog->show();
      }));
}

int OptionsWidget::sensitivityToSlider(const float sensitivity) {
  return static_cast<int>(std::round(sensitivity * 100.0f));
}

float OptionsWidget::sliderToSensitivity(const int sliderValue) {
  return static_cast<float>(sliderValue) / 100.0f;
}

}  // namespace hole_punch
