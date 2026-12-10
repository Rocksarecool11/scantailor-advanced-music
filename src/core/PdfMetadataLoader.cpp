// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

// src/core/PdfMetadataLoader.cpp
#include "PdfMetadataLoader.h"

#include <QIODevice>
#include <poppler/qt5/poppler-qt5.h>

#include "ImageMetadata.h"

ImageMetadataLoader::Status PdfMetadataLoader::loadMetadata(
    QIODevice& ioDevice,
    const VirtualFunction<void, const ImageMetadata&>& out) {
  if (ioDevice.peek(5) != QByteArray("%PDF-")) {
    return FORMAT_NOT_RECOGNIZED;
  }
  const QByteArray data = ioDevice.readAll();
  if (data.isEmpty()) {
    return GENERIC_ERROR;
  }

  std::unique_ptr<Poppler::Document> doc(Poppler::Document::loadFromData(data));
  if (!doc || doc->isLocked()) {
    return GENERIC_ERROR;
  }

  const int pageCount = doc->numPages();
  if (pageCount <= 0) {
    return NO_IMAGES;
  }

  constexpr int targetDpi = 300;
  for (int i = 0; i < pageCount; ++i) {
    std::unique_ptr<Poppler::Page> page(doc->page(i));
    if (!page) {
      return GENERIC_ERROR;
    }

    const QSizeF pageSizePts = page->pageSizeF();
    const int widthPx = qRound(pageSizePts.width() / 72.0 * targetDpi);
    const int heightPx = qRound(pageSizePts.height() / 72.0 * targetDpi);
    out(ImageMetadata(QSize(widthPx, heightPx), Dpi(targetDpi, targetDpi)));
  }

  return LOADED;
}
