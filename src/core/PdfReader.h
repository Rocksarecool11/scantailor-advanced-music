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