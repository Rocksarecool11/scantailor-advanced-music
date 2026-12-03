// Copyright (C) 2019  Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#ifndef HOLE_PUNCH_CACHE_DRIVEN_TASK_H_
#define HOLE_PUNCH_CACHE_DRIVEN_TASK_H_

#include <memory>
#include "NonCopyable.h"
#include "filters/select_content/CacheDrivenTask.h"

class PageInfo;
class AbstractFilterDataCollector;
class ImageTransformation;

namespace hole_punch {

class Settings;

class CacheDrivenTask {
  DECLARE_NON_COPYABLE(CacheDrivenTask)
 public:
  CacheDrivenTask(std::shared_ptr<Settings> settings,
                  std::shared_ptr<select_content::CacheDrivenTask> nextTask);

  ~CacheDrivenTask();

  void process(const PageInfo& pageInfo,
               AbstractFilterDataCollector* collector,
               const ImageTransformation& xform);

 private:
  std::shared_ptr<select_content::CacheDrivenTask> m_nextTask;
  std::shared_ptr<Settings> m_settings;
};

}  // namespace hole_punch

#endif  // HOLE_PUNCH_CACHE_DRIVEN_TASK_H_