// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#include "PdfWriter.h"

#include <QImage>
#include <QPageSize>
#include <QPainter>
#include <QPdfWriter>
#include <QSizeF>

#include "Dpm.h"

// ── Helpers ──────────────────────────────────────────────────────────────────

int PdfWriter::dpmToDpi(const int dpm) {
  // 1 inch = 0.0254 metres  →  dpi = dpm * 0.0254
  return qRound(dpm * 0.0254);
}

bool PdfWriter::renderPage(QPainter& painter, const QImage& image) {
  if (image.isNull()) {
    return false;
  }
  // Draw image to fill the entire current page rect
  const QRectF pageRect(painter.viewport());
  painter.drawImage(pageRect, image);
  return true;
}

// ── Public API ────────────────────────────────────────────────────────────────

bool PdfWriter::writeImage(const QString& filePath, const QImage& image, const Dpm& dpm) {
  if (image.isNull() || filePath.isEmpty()) {
    return false;
  }

  QPdfWriter writer(filePath);

  // Set resolution
  const int dpi = dpmToDpi(dpm.horizontal());
  writer.setResolution(dpi);

  // Set page size to exactly match the image dimensions in inches
  const double widthInches  = static_cast<double>(image.width())  / dpi;
  const double heightInches = static_cast<double>(image.height()) / dpi;
  writer.setPageSize(QPageSize(QSizeF(widthInches * 25.4, heightInches * 25.4),
                               QPageSize::Millimeter));
  writer.setPageMargins(QMarginsF(0, 0, 0, 0));

  QPainter painter(&writer);
  if (!painter.isActive()) {
    return false;
  }

  const bool ok = renderPage(painter, image);
  painter.end();
  return ok;
}

bool PdfWriter::writeImages(const QString& filePath, const QList<QImage>& images, const Dpm& dpm) {
  if (images.isEmpty() || filePath.isEmpty()) {
    return false;
  }

  QPdfWriter writer(filePath);

  const int dpi = dpmToDpi(dpm.horizontal());
  writer.setResolution(dpi);
  writer.setPageMargins(QMarginsF(0, 0, 0, 0));

  QPainter painter(&writer);
  if (!painter.isActive()) {
    return false;
  }

  for (int i = 0; i < images.size(); ++i) {
    const QImage& image = images[i];
    if (image.isNull()) {
      continue;
    }

    // Resize page to match this image
    const double widthInches  = static_cast<double>(image.width())  / dpi;
    const double heightInches = static_cast<double>(image.height()) / dpi;
    writer.setPageSize(QPageSize(QSizeF(widthInches * 25.4, heightInches * 25.4),
                                 QPageSize::Millimeter));

    if (i > 0) {
      writer.newPage();  // advance to next PDF page
    }

    if (!renderPage(painter, image)) {
      painter.end();
      return false;
    }
  }

  painter.end();
  return true;
}
