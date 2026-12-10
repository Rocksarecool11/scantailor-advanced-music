// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#ifndef SCANTAILOR_CORE_PDFEXPORTER_H_
#define SCANTAILOR_CORE_PDFEXPORTER_H_

#include <QString>
#include <QStringList>

class PdfExporter {
 public:
  /**
   * \brief Exports a list of image files to a single multi-page PDF.
   * Images are loaded and rendered one at a time to keep RAM usage minimal.
   */
  static bool exportPages(const QStringList& imagePaths, const QString& pdfPath, QString* error = nullptr);
};

#endif  // SCANTAILOR_CORE_PDFEXPORTER_H_
