// Copyright (C) 2019  Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#include <FilterData.h>

#include <QColor>
#include <boost/test/unit_test.hpp>

namespace Tests {
BOOST_AUTO_TEST_SUITE(FilterDataTestSuite)

BOOST_AUTO_TEST_CASE(test_replacing_image_preserves_params_and_recomputes_grayscale) {
  QImage original(1, 1, QImage::Format_RGB32);
  original.fill(Qt::black);
  FilterData data(original);
  data.updateImageParams(ImageSettings::PageParams(imageproc::BinaryThreshold(73), false));

  QImage replacement(3, 2, QImage::Format_RGB32);
  replacement.fill(Qt::white);

  const FilterData replaced(data, replacement);

  BOOST_CHECK(replaced.origImage() == replacement);
  BOOST_CHECK_EQUAL(replaced.grayImage().width(), replacement.width());
  BOOST_CHECK_EQUAL(replaced.grayImage().height(), replacement.height());
  BOOST_CHECK_EQUAL(QColor(replaced.grayImage().toQImage().pixel(0, 0)).value(), 255);
  BOOST_CHECK_EQUAL(int(replaced.bwThreshold()), 73);
  BOOST_CHECK(!replaced.isBlackOnWhite());
}

BOOST_AUTO_TEST_SUITE_END()
}  // namespace Tests
