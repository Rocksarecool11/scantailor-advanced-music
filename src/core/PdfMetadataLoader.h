// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

// src/core/PdfMetadataLoader.h
#ifndef SCANTAILOR_PDFMETADATALOADER_H_
#define SCANTAILOR_PDFMETADATALOADER_H_

#include "ImageMetadataLoader.h"
#include "VirtualFunction.h"

class PdfMetadataLoader : public ImageMetadataLoader {
 public:
  Status loadMetadata(QIODevice& ioDevice, const VirtualFunction<void, const ImageMetadata&>& out) override;
};

#endif
