#pragma once

namespace unideskinput::azur_promilia {

// Base class for the per-page UI fixes.
class Page {
 public:
  virtual ~Page() = default;

  virtual void OnPreOpen(void* page) {
  }
  virtual void OnClosed() {
  }
};

}  // namespace unideskinput::azur_promilia
