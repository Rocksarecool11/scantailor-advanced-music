// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#include "PdfReader.h"

#include <poppler/cpp/poppler-document.h>
#include <poppler/cpp/poppler-page.h>
#include <poppler/cpp/poppler-page-renderer.h>
#include <QSettings>
#include <cstring>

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

  std::unique_ptr<poppler::document> doc(
      poppler::document::load_from_file(filePath.toStdString()));
  if (!doc || doc->is_encrypted() || pageNum < 0 || pageNum >= doc->pages()) {
    return QImage();
  }

  std::unique_ptr<poppler::page> page(doc->create_page(pageNum));
  if (!page) {
    return QImage();
  }

  poppler::page_renderer renderer;
  renderer.set_image_format(poppler::image::format_rgb24);
  renderer.set_render_hint(poppler::page_renderer::antialiasing, true);
  renderer.set_render_hint(poppler::page_renderer::text_antialiasing, true);
  poppler::image rendered = renderer.render_page(page.get(), dpi, dpi);
  if (!rendered.is_valid()) {
    return QImage();
  }

  QImage img(rendered.width(), rendered.height(), QImage::Format_RGB888);
  if (img.isNull()) {
    return QImage();
  }
  for (int y = 0; y < rendered.height(); ++y) {
    std::memcpy(
        img.scanLine(y),
        rendered.const_data() + y * rendered.bytes_per_row(),
        rendered.width() * 3);
  }

  // Convert DPI to dots-per-meter so ScanTailor knows the exact physical dimensions
  const int dpm = qRound(dpi / 0.0254);
  img.setDotsPerMeterX(dpm);
  img.setDotsPerMeterY(dpm);
  return img;
}
