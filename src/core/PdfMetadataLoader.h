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