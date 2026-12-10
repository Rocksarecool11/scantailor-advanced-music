// Copyright (C) 2026  Elijah Seabaugh <Eeseabaugh@icloud.com>, Copyright (C) 2019 Joseph Artsimovich <joseph.artsimovich@gmail.com>, 4lex4 <4lex49@zoho.com>
// Use of this source code is governed by the GNU GPLv3 license that can be found in the LICENSE file.

#ifndef SCANTAILOR_HOLEPUNCH_SETTINGS_H_
#define SCANTAILOR_HOLEPUNCH_SETTINGS_H_
#include <QMutex>
#include <QRect>
#include <map>
#include <memory>
#include <vector>
#include "AbstractRelinker.h"
#include <set>
#include "NonCopyable.h"
#include "PageId.h"

namespace hole_punch {

// ── Mode ────────────────────────────────────────────────────
enum class Mode {
  AUTO,    // silently remove all detected punches
  MANUAL   // show candidate overlays and let the user confirm them
};

// ── Per-punch record ────────────────────────────────────────
struct HolePunchRecord {
  QRect boundingBox;  // where the punch is
  bool confirmed;     // true = erase it, false = user said keep it

  HolePunchRecord(const QRect& bbox, bool confirmed)
      : boundingBox(bbox), confirmed(confirmed) {}
};

// ── Per-page parameters ─────────────────────────────────────
class Params {
 public:
  Params();  // defaults: AUTO mode, 0.5 sensitivity, empty punch list

  Mode mode() const { return m_mode; }
  void setMode(Mode mode) { m_mode = mode; }

  float sensitivity() const { return m_sensitivity; }
  void setSensitivity(float sensitivity);

  const std::vector<HolePunchRecord>& detectedPunches() const { return m_detectedPunches; }
  void setDetectedPunches(const std::vector<HolePunchRecord>& punches) { m_detectedPunches = punches; }
  void clearPunches() { m_detectedPunches.clear(); }

 private:
  Mode m_mode;
  float m_sensitivity;
  std::vector<HolePunchRecord> m_detectedPunches;
};

// ── Settings (stores Params per page) ───────────────────────
class Settings {
  DECLARE_NON_COPYABLE(Settings)

 public:
  Settings();
  ~Settings();

  void clear();

  // Returns nullptr if no params saved for this page yet
  std::unique_ptr<Params> getPageParams(const PageId& pageId) const;

  void setPageParams(const PageId& pageId, const Params& params);

  void performRelinking(const AbstractRelinker& relinker);

  void clearPageParams(const PageId& pageId); 

  void setMultiplePageParams(const std::set<PageId>& pages, const Params& params);

  bool isParamsNull(const PageId& pageId) const;

 private:
  mutable QMutex m_mutex;
  using PerPageParams = std::map<PageId, Params>;
  PerPageParams m_perPageParams;
};

}  // namespace hole_punch

#endif  // ifndef SCANTAILOR_HOLEPUNCH_SETTINGS_H_
