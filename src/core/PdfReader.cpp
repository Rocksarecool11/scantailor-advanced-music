// src/core/PdfReader.cpp
#include "PdfReader.h"

#include <poppler/qt5/poppler-qt5.h>
#include <QImage>

QImage PdfReader::readImage(const QString& filePath, const int pageNum) {
  std::unique_ptr<Poppler::Document> doc(Poppler::Document::load(filePath));

  if (!doc || doc->isLocked()) {
    return QImage();
  }

  std::unique_ptr<Poppler::Page> page(doc->page(pageNum));
  if (!page) {
    return QImage();
  }

  // Disable antialiasing for crisp binary-style music score rendering
  doc->setRenderHint(Poppler::Document::Antialiasing, false);
  doc->setRenderHint(Poppler::Document::TextAntialiasing, false);

  // 300 DPI is ideal for music score cleaning
  return page->renderToImage(300.0, 300.0);
}

bool PdfReader::canRead(const QString& filePath) {
  return filePath.endsWith(".pdf", Qt::CaseInsensitive);
}