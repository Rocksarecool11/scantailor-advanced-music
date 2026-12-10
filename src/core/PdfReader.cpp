// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#include "PdfReader.h"

#include <poppler/qt5/poppler-qt5.h>
#include <QSettings>

int PdfReader::s_defaultDpi = 0;

int PdfReader::defaultDpi() {
  if (s_defaultDpi <= 0) {
    QSettings settings;
    s_defaultDpi = settings.value("pdf/importDpi", 300).toInt();
    if (s_defaultDpi <= 0) {
      s_defaultDpi = 300;
    }
  }
  return s_defaultDpi;
}

void PdfReader::setDefaultDpi(int dpi) {
  if (dpi > 0) {
    s_defaultDpi = dpi;
    QSettings settings;
    settings.setValue("pdf/importDpi", dpi);
  }
}

bool PdfReader::canRead(const QString& filePath) {
  return filePath.endsWith(".pdf", Qt::CaseInsensitive);
}

QImage PdfReader::readImage(const QString& filePath, const int pageNum, int dpi) {
  if (dpi <= 0) {
    dpi = defaultDpi();
  }

  std::unique_ptr<Poppler::Document> doc(Poppler::Document::load(filePath));
  if (!doc || doc->isLocked() || pageNum < 0 || pageNum >= doc->numPages()) {
    return QImage();
  }

  std::unique_ptr<Poppler::Page> page(doc->page(pageNum));
  if (!page) {
    return QImage();
  }

  // Render the PDF page to a QImage at the chosen DPI
  QImage img = page->renderToImage(dpi, dpi);
  if (!img.isNull()) {
    // Convert DPI to dots-per-meter so ScanTailor knows the exact physical dimensions
    const int dpm = qRound(dpi / 0.0254);
    img.setDotsPerMeterX(dpm);
    img.setDotsPerMeterY(dpm);
  }
  return img;
}
