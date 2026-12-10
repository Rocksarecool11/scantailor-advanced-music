// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#ifndef SCANTAILOR_CORE_PDFWRITER_H_
#define SCANTAILOR_CORE_PDFWRITER_H_

#include <QString>
#include <QList>

class QImage;
class Dpm;

class PdfWriter {
 public:
  /**
   * \brief Writes a single QImage as a one-page PDF file.
   *
   * \param filePath The full path to the output .pdf file.
   * \param image    The image to write. Writing a null image will fail.
   * \param dpm      Resolution of the image in dots-per-metre.
   * \return True on success, false on failure.
   */
  static bool writeImage(const QString& filePath, const QImage& image, const Dpm& dpm);

  /**
   * \brief Writes multiple QImages as a multi-page PDF file.
   *
   * \param filePath The full path to the output .pdf file.
   * \param images   Ordered list of page images. Empty list will fail.
   * \param dpm      Resolution applied to all pages.
   * \return True on success, false on failure.
   */
  static bool writeImages(const QString& filePath, const QList<QImage>& images, const Dpm& dpm);

 private:
  // Converts Dpm to dots-per-inch for QPdfWriter
  static int dpmToDpi(int dpm);

  // Renders a single QImage onto the current QPainter page
  static bool renderPage(class QPainter& painter, const QImage& image);
};

#endif  // ifndef SCANTAILOR_CORE_PDFWRITER_H_
