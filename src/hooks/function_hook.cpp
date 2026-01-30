#include "function_hook.hpp"

#include "core.hpp"

namespace ets2_la_plugin {
CFunctionHook::~CFunctionHook() { this->remove(); }

CFunctionHook::Enum CFunctionHook::create() {
  if (this->subhook_) {
    return this->status_;
  }

  this->subhook_ = subhook_new(
      reinterpret_cast<void *>(this->original_address_),
      reinterpret_cast<void *>(this->hk_address_), SUBHOOK_TRAMPOLINE);

  if (!this->subhook_) {
    CCore::g_instance->error("Could not create subhook '{}'", this->name_);
    this->status_ = FAILED;
    return this->status_;
  }

  // Store the trampoline so get_original() works
  this->original_fn_ =
      reinterpret_cast<uint64_t>(subhook_get_trampoline(this->subhook_));

  this->status_ = CREATED;
  return this->status_;
}

CHook::Enum CFunctionHook::hook() {
  CCore::g_instance->debug("Hooking '{}' @ {:x}", this->name_,
                           this->original_address_);

  if (this->status_ == UNHOOKED) {
    this->create();
  }

  if (this->status_ == FAILED) {
    CCore::g_instance->error("Status is FAILED, could not enable '{}' hook",
                             this->name_);
    return this->status_;
  }

  if (subhook_install(this->subhook_) != 0) {
    CCore::g_instance->error("Could not enable '{}' hook", this->name_);
    this->status_ = FAILED;
    return this->status_;
  }

  this->status_ = HOOKED;
  return this->status_;
}

CHook::Enum CFunctionHook::unhook() {
  CCore::g_instance->debug("Unhooking '{}' @ {:x}", this->name_,
                           this->original_address_);

  if (this->subhook_ && subhook_remove(this->subhook_) != 0) {
    CCore::g_instance->error("Could not disable '{}' hook", this->name_);
    this->status_ = FAILED;
    return this->status_;
  }

  this->status_ = CREATED;
  return this->status_;
}

CFunctionHook::Enum CFunctionHook::remove() {
  if (this->subhook_) {
    subhook_remove(this->subhook_);
    subhook_free(this->subhook_);
    this->subhook_ = nullptr;
  }

  this->status_ = UNHOOKED;
  return this->status_;
}
} // namespace ets2_la_plugin
