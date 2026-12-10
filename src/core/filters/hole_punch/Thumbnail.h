// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#ifndef SCANTAILOR_HOLEPUNCH_THUMBNAIL_H_
#define SCANTAILOR_HOLEPUNCH_THUMBNAIL_H_

#include <memory>
#include "ThumbnailBase.h"

class QSizeF;
class ThumbnailPixmapCache;
class ImageId;
class ImageTransformation;

namespace hole_punch {

class Thumbnail : public ThumbnailBase {
 public:
  Thumbnail(std::shared_ptr<ThumbnailPixmapCache> thumbnailCache,
            const QSizeF& maxSize,
            const ImageId& imageId,
            const ImageTransformation& xform);

  void paintOverImage(QPainter& painter,
                      const QTransform& imageToDisplay,
                      const QTransform& thumbToDisplay) override;
};

}  // namespace hole_punch

#endif  // SCANTAILOR_HOLEPUNCH_THUMBNAIL_H_
