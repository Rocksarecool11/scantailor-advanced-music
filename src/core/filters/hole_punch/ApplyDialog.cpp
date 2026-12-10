// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#include "ApplyDialog.h"

#include <QButtonGroup>
#include <QDialogButtonBox>
#include <QGroupBox>
#include <QRadioButton>
#include <QVBoxLayout>

#include "PageSelectionAccessor.h"

namespace hole_punch {

ApplyDialog::ApplyDialog(QWidget* parent,
                         const PageId& currentPage,
                         const PageSelectionAccessor& pageSelectionAccessor)
    : QDialog(parent),
      m_pages(pageSelectionAccessor.allPages()),
      m_currentPage(currentPage),
      m_selectedPages(pageSelectionAccessor.selectedPages()),
      m_scopeGroup(new QButtonGroup(this)) {
  auto* layout = new QVBoxLayout(this);
  auto* scopeBox = new QGroupBox(tr("Apply to"), this);
  auto* scopeLayout = new QVBoxLayout(scopeBox);

  const auto addOption = [this, scopeLayout](const QString& text, const int id, const bool checked = false) {
    auto* button = new QRadioButton(text, scopeLayout->parentWidget());
    m_scopeGroup->addButton(button, id);
    scopeLayout->addWidget(button);
    button->setChecked(checked);
    return button;
  };

  addOption(tr("This page only (already applied)"), 0, true);
  addOption(tr("All pages"), 1);
  addOption(tr("This page and the following ones"), 2);
  addOption(tr("Every other page"), 3);
  addOption(tr("This page and the following every other page"), 4);
  auto* selectedPages = addOption(tr("Selected pages"), 5);
  auto* everyOtherSelected = addOption(tr("Every other selected page"), 6);
  if (m_selectedPages.size() <= 1) {
    selectedPages->setEnabled(false);
    everyOtherSelected->setEnabled(false);
  }

  layout->addWidget(scopeBox);
  auto* buttonBox = new QDialogButtonBox(QDialogButtonBox::Cancel | QDialogButtonBox::Ok, this);
  layout->addWidget(buttonBox);
  connect(buttonBox, &QDialogButtonBox::accepted, this, &ApplyDialog::onSubmit);
  connect(buttonBox, &QDialogButtonBox::rejected, this, &ApplyDialog::reject);
}

ApplyDialog::~ApplyDialog() = default;

void ApplyDialog::onSubmit() {
  std::set<PageId> pages;
  switch (m_scopeGroup->checkedId()) {
    case 1:
      m_pages.selectAll().swap(pages);
      emit appliedToAllPages(pages);
      break;
    case 2:
      m_pages.selectPagePlusFollowers(m_currentPage).swap(pages);
      emit appliedTo(pages);
      break;
    case 3:
      m_pages.selectEveryOther(m_currentPage).swap(pages);
      emit appliedTo(pages);
      break;
    case 4: {
      std::set<PageId> followingPages;
      m_pages.selectPagePlusFollowers(m_currentPage).swap(followingPages);
      int index = 0;
      for (const PageId& page : followingPages) {
        if (index++ % 2 == 0) {
          pages.insert(page);
        }
      }
      emit appliedTo(pages);
      break;
    }
    case 5:
      emit appliedTo(m_selectedPages);
      break;
    case 6: {
      int index = 0;
      for (const PageId& page : m_selectedPages) {
        if (index++ % 2 == 0) {
          pages.insert(page);
        }
      }
      emit appliedTo(pages);
      break;
    }
    default:
      break;
  }
  accept();
}

}  // namespace hole_punch
