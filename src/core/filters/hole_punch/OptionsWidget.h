// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#ifndef SCANTAILOR_HOLEPUNCH_OPTIONSWIDGET_H_
#define SCANTAILOR_HOLEPUNCH_OPTIONSWIDGET_H_

#include <core/ConnectionManager.h>

#include <QListWidgetItem>
#include <memory>
#include <set>
#include <vector>

#include "FilterOptionsWidget.h"
#include "PageId.h"
#include "PageSelectionAccessor.h"
#include "Settings.h"
#include "ui_OptionsWidget.h"

namespace hole_punch {

class Settings;

class OptionsWidget : public FilterOptionsWidget, private Ui::OptionsWidget {
  Q_OBJECT

 public:
  class UiData {
   public:
    UiData();
    ~UiData();

    void setMode(Mode mode);
    Mode mode() const;

    void setSensitivity(float sensitivity);
    float sensitivity() const;

    void setDetectedPunches(const std::vector<HolePunchRecord>& punches);
    const std::vector<HolePunchRecord>& detectedPunches() const;

   private:
    Mode m_mode;
    float m_sensitivity;
    std::vector<HolePunchRecord> m_detectedPunches;
  };

  OptionsWidget(std::shared_ptr<Settings> settings, const PageSelectionAccessor& pageSelectionAccessor);
  ~OptionsWidget() override;

 public:
  void preUpdateUI(const PageId& pageId);
  void postUpdateUI(const UiData& uiData);

 signals:
  void sensitivityChangedExternally(float sensitivity);

 private slots:
  void modeChanged(bool autoMode);
  void sensitivitySliderChanged(int value);
  void punchConfirmationChanged(QListWidgetItem* item);
  void appliedTo(const std::set<PageId>& pages);
  void appliedToAllPages(const std::set<PageId>& pages);

 private:
  void updateModeIndication(Mode mode);
  void updateDetectedPunchesList(const std::vector<HolePunchRecord>& punches);
  void commitCurrentParams();
  void setupUiConnections();

  static float sliderToSensitivity(int sliderValue);
  static int sensitivityToSlider(float sensitivity);

  std::shared_ptr<Settings> m_settings;
  PageId m_pageId;
  UiData m_uiData;

  PageSelectionAccessor m_pageSelectionAccessor;
  ConnectionManager m_connectionManager;
};

inline void OptionsWidget::UiData::setMode(const Mode mode) {
  m_mode = mode;
}

inline Mode OptionsWidget::UiData::mode() const {
  return m_mode;
}

inline void OptionsWidget::UiData::setSensitivity(const float sensitivity) {
  m_sensitivity = sensitivity;
}

inline float OptionsWidget::UiData::sensitivity() const {
  return m_sensitivity;
}

inline void OptionsWidget::UiData::setDetectedPunches(const std::vector<HolePunchRecord>& punches) {
  m_detectedPunches = punches;
}

inline const std::vector<HolePunchRecord>& OptionsWidget::UiData::detectedPunches() const {
  return m_detectedPunches;
}

}  // namespace hole_punch

#endif  // ifndef SCANTAILOR_HOLEPUNCH_OPTIONSWIDGET_H_
