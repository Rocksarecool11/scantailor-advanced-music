// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#ifndef SCANTAILOR_HOLEPUNCH_FILTER_H_
#define SCANTAILOR_HOLEPUNCH_FILTER_H_

#include <QCoreApplication>
#include <memory>
#include "AbstractFilter.h"
#include "FilterResult.h"
#include "NonCopyable.h"
#include "PageView.h"
#include "SafeDeletingQObjectPtr.h"
#include "Settings.h"

class QString;
class PageSelectionAccessor;
class ThumbnailPixmapCache;
class ThumbnailBase;
class QSizeF;

namespace select_content {
class Task;
class CacheDrivenTask;
}  // namespace select_content

namespace hole_punch {

class OptionsWidget;
class Task;
class CacheDrivenTask;
class Settings;

class Filter : public AbstractFilter {
  DECLARE_NON_COPYABLE(Filter)
  Q_DECLARE_TR_FUNCTIONS(hole_punch::Filter)

 public:
  explicit Filter(const PageSelectionAccessor& pageSelectionAccessor);
  ~Filter() override;

  QString getName() const override;
  PageView getView() const override;

  void performRelinking(const AbstractRelinker& relinker) override;
  void preUpdateUI(FilterUiInterface* ui, const PageInfo& pageInfo) override;

  QDomElement saveSettings(const ProjectWriter& writer, QDomDocument& doc) const override;
  void loadSettings(const ProjectReader& reader, const QDomElement& filtersEl) override;
  void loadDefaultSettings(const PageInfo& pageInfo) override;

  // NOTE: nextTask is select_content because we sit just before it
  std::shared_ptr<Task> createTask(const PageId& pageId,
                                   std::shared_ptr<select_content::Task> nextTask,
                                   bool batchProcessing,
                                   bool debug);

  std::shared_ptr<CacheDrivenTask> createCacheDrivenTask(
      std::shared_ptr<select_content::CacheDrivenTask> nextTask);

  OptionsWidget* optionsWidget();

 private:
  void writeParams(QDomDocument& doc, QDomElement& filterEl,
                   const PageId& pageId, int numericId) const;

  std::shared_ptr<Settings> m_settings;
  SafeDeletingQObjectPtr<OptionsWidget> m_optionsWidget;
};

}  // namespace hole_punch

#endif  // ifndef SCANTAILOR_HOLEPUNCH_FILTER_H_
