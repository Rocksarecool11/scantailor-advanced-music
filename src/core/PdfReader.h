// src/core/PdfReader.h
#ifndef SCANTAILOR_PDFREADER_H_
#define SCANTAILOR_PDFREADER_H_

#include <QImage>
#include <QString>

class PdfReader {
 public:
  // Rasterizes a single page from a PDF file at 300 DPI
  static QImage readImage(const QString& filePath, int pageNum);

  // Returns true if the file at this path is a PDF
  static bool canRead(const QString& filePath);
};

#endif