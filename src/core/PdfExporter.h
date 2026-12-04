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