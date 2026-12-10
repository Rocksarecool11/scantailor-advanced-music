// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

// src/core/PdfReader.h
#ifndef SCANTAILOR_PDFREADER_H_
#define SCANTAILOR_PDFREADER_H_

#include <QImage>
#include <QString>

class PdfReader {
 public:
  // Rasterizes a single page from a PDF file at the specified DPI (defaults to defaultDpi())
  static QImage readImage(const QString& filePath, int pageNum, int dpi = 0);

  // Returns true if the file at this path is a PDF
  static bool canRead(const QString& filePath);

  // Global configured DPI for PDF importing
  static int defaultDpi();
  static void setDefaultDpi(int dpi);

 private:
  static int s_defaultDpi;
};

#endif
