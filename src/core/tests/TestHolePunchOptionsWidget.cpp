// Copyright (C) 2019  Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#include <filters/hole_punch/OptionsWidget.h>

#include <QApplication>
#include <QListWidget>
#include <QPushButton>
#include <PageSequence.h>
#include <boost/test/unit_test.hpp>

#include <memory>

namespace Tests {
namespace {

class EmptyPageSelectionProvider : public PageSelectionProvider {
 public:
  PageSequence allPages() const override { return {}; }
  std::set<PageId> selectedPages() const override { return {}; }
  std::vector<PageRange> selectedRanges() const override { return {}; }
};

struct QApplicationFixture {
  QApplicationFixture() {
    qputenv("QT_QPA_PLATFORM", QByteArray("offscreen"));
    static int argc = 1;
    static char appName[] = "core_tests";
    static char* argv[] = {appName, nullptr};
    m_application = std::make_unique<QApplication>(argc, argv);
  }

  std::unique_ptr<QApplication> m_application;
};

}  // namespace

BOOST_GLOBAL_FIXTURE(QApplicationFixture);

BOOST_AUTO_TEST_SUITE(HolePunchOptionsWidgetTestSuite)

BOOST_AUTO_TEST_CASE(test_manual_mode_and_confirmation_are_saved) {
  auto settings = std::make_shared<hole_punch::Settings>();
  const PageId pageId(ImageId(QStringLiteral("/tmp/hole-punch-options-test.png")));
  settings->setPageParams(pageId, hole_punch::Params());

  auto provider = std::make_shared<EmptyPageSelectionProvider>();
  hole_punch::OptionsWidget widget(settings, PageSelectionAccessor(provider));
  widget.preUpdateUI(pageId);

  int reloadCount = 0;
  QObject::connect(&widget, &FilterOptionsWidget::reloadRequested, [&reloadCount]() { ++reloadCount; });

  auto* manualButton = widget.findChild<QPushButton*>(QStringLiteral("manualBtn"));
  auto* detectedPunchesList = widget.findChild<QListWidget*>(QStringLiteral("detectedPunchesList"));
  BOOST_REQUIRE(manualButton);
  BOOST_REQUIRE(detectedPunchesList);

  manualButton->click();
  std::unique_ptr<hole_punch::Params> params(settings->getPageParams(pageId));
  BOOST_REQUIRE(params);
  BOOST_CHECK(params->mode() == hole_punch::Mode::MANUAL);
  BOOST_CHECK_EQUAL(reloadCount, 1);
  BOOST_CHECK(!detectedPunchesList->isHidden());

  hole_punch::HolePunchRecord punch(QRect(10, 20, 30, 30), false);
  params->setDetectedPunches({punch});
  settings->setPageParams(pageId, *params);

  hole_punch::OptionsWidget::UiData uiData;
  uiData.setMode(hole_punch::Mode::MANUAL);
  uiData.setDetectedPunches({punch});
  widget.postUpdateUI(uiData);
  BOOST_REQUIRE_EQUAL(detectedPunchesList->count(), 1);
  BOOST_CHECK(detectedPunchesList->item(0)->checkState() == Qt::Unchecked);

  detectedPunchesList->item(0)->setCheckState(Qt::Checked);
  params = settings->getPageParams(pageId);
  BOOST_REQUIRE(params);
  BOOST_REQUIRE_EQUAL(params->detectedPunches().size(), 1);
  BOOST_CHECK(params->detectedPunches()[0].confirmed);
  BOOST_CHECK_EQUAL(reloadCount, 2);
}

BOOST_AUTO_TEST_SUITE_END()
}  // namespace Tests
