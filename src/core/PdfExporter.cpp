// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#include "PdfExporter.h"

#include <QImage>
#include <QPageSize>
#include <QPainter>
#include <QPdfWriter>

#include "ImageId.h"
#include "ImageLoader.h"

namespace {
int imageDpi(const QImage& img) {
  const int dpi = qRound(img.dotsPerMeterX() * 0.0254);
  return dpi > 0 ? dpi : 300;
}
}  // namespace

bool PdfExporter::exportPages(const QStringList& imagePaths, const QString& pdfPath, QString* error) {
  auto fail = [error](const QString& msg) {
    if (error) {
      *error = msg;
    }
    return false;
  };

  if (imagePaths.isEmpty()) {
    return fail(QObject::tr("No pages to export."));
  }

  QPdfWriter writer(pdfPath);
  writer.setCreator("ScanTailor Advanced");
  writer.setPageMargins(QMarginsF(0, 0, 0, 0));

  std::unique_ptr<QPainter> painter;
  int writerDpi = 0;
  int pagesWritten = 0;

  for (const QString& path : imagePaths) {
    const QImage image = ImageLoader::load(ImageId(path));
    if (image.isNull()) {
      continue;
    }

    const int dpi = imageDpi(image);
    const double widthMm = image.width() * 25.4 / dpi;
    const double heightMm = image.height() * 25.4 / dpi;
    writer.setPageSize(QPageSize(QSizeF(widthMm, heightMm), QPageSize::Millimeter));

    if (!painter) {
      writerDpi = dpi;
      writer.setResolution(writerDpi);
      painter = std::make_unique<QPainter>(&writer);
      if (!painter->isActive()) {
        return fail(QObject::tr("Could not open %1 for writing.").arg(pdfPath));
      }
    } else {
      writer.newPage();
    }

    const QRectF target(0, 0, image.width() * double(writerDpi) / dpi, image.height() * double(writerDpi) / dpi);
    painter->drawImage(target, image);
    ++pagesWritten;
  }

  if (painter) {
    painter->end();
  }

  if (pagesWritten == 0) {
    return fail(QObject::tr("No output images were ready. Please run batch processing first."));
  }

  return true;
}
