// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#include "Thumbnail.h"

#include <QPainter>
#include "ImageTransformation.h"

namespace hole_punch {

Thumbnail::Thumbnail(std::shared_ptr<ThumbnailPixmapCache> thumbnailCache,
                     const QSizeF& maxSize,
                     const ImageId& imageId,
                     const ImageTransformation& xform)
    : ThumbnailBase(std::move(thumbnailCache), maxSize, imageId, xform) {}

void Thumbnail::paintOverImage(QPainter& painter,
                               const QTransform& imageToDisplay,
                               const QTransform& thumbToDisplay) {
  // If you want to draw indicators over the thumbnail (e.g. small marks where hole punches are),
  // you can draw them here. Otherwise, leaving it empty renders the clean page.
}

}  // namespace hole_punch
