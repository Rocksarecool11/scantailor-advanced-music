// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

// src/core/PdfMetadataLoader.cpp
#include "PdfMetadataLoader.h"

#include <QIODevice>
#include <poppler/cpp/poppler-document.h>
#include <poppler/cpp/poppler-page.h>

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

  std::unique_ptr<poppler::document> doc(
      poppler::document::load_from_raw_data(data.constData(), data.size()));
  if (!doc || doc->is_encrypted()) {
    return GENERIC_ERROR;
  }

  const int pageCount = doc->pages();
  if (pageCount <= 0) {
    return NO_IMAGES;
  }

  constexpr int targetDpi = 300;
  for (int i = 0; i < pageCount; ++i) {
    std::unique_ptr<poppler::page> page(doc->create_page(i));
    if (!page) {
      return GENERIC_ERROR;
    }

    const poppler::rectf pageRect = page->page_rect();
    const int widthPx = qRound(pageRect.width() / 72.0 * targetDpi);
    const int heightPx = qRound(pageRect.height() / 72.0 * targetDpi);
    out(ImageMetadata(QSize(widthPx, heightPx), Dpi(targetDpi, targetDpi)));
  }

  return LOADED;
}
