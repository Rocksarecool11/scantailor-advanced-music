// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.
#ifndef SCANTAILOR_HOLE_PUNCH_APPLYDIALOG_H_
#define SCANTAILOR_HOLE_PUNCH_APPLYDIALOG_H_

#include <QDialog>
#include <set>

#include "PageId.h"
#include "PageSequence.h"

class QButtonGroup;
class PageSelectionAccessor;

namespace hole_punch {

class ApplyDialog : public QDialog {
  Q_OBJECT

 public:
  ApplyDialog(QWidget* parent, const PageId& currentPage, const PageSelectionAccessor& pageSelectionAccessor);
  ~ApplyDialog() override;

 signals:
  void appliedTo(const std::set<PageId>& pages);
  void appliedToAllPages(const std::set<PageId>& pages);

 private slots:
  void onSubmit();

 private:
  PageSequence m_pages;
  PageId m_currentPage;
  std::set<PageId> m_selectedPages;
  QButtonGroup* m_scopeGroup;
};

}  // namespace hole_punch

#endif  // SCANTAILOR_HOLE_PUNCH_APPLYDIALOG_H_
