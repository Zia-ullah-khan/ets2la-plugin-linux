#include "vtable_hook.hpp"

#include "core.hpp"
#include "platform_utils.hpp"

namespace ets2_la_plugin {
CVirtualFunctionHook::~CVirtualFunctionHook() { this->unhook(); }

CHook::Enum CVirtualFunctionHook::hook() {
  CCore::g_instance->debug("Hooking vfunc '{}' @ {:x}", this->name_,
                           this->original_address_);

  this->original_fn_ = *reinterpret_cast<uint64_t *>(this->original_address_);

#ifdef _WIN32
  DWORD old_protect;
  if (!VirtualProtect(reinterpret_cast<LPVOID>(this->original_address_), 8,
                      PAGE_EXECUTE_READWRITE, &old_protect)) {
    CCore::g_instance->error(
        "Could not change protection for the '{}' virtual function",
        this->name_);
    return this->status_;
  }
  *reinterpret_cast<uint64_t *>(this->original_address_) = this->hk_address_;
  VirtualProtect(reinterpret_cast<LPVOID>(this->original_address_), 8,
                 old_protect, nullptr);
#else
  size_t page_size = sysconf(_SC_PAGESIZE);
  uintptr_t addr = this->original_address_;
  uintptr_t page_start = addr & ~(page_size - 1);

  // Unprotect 8 bytes (sizeof uint64_t)
  // Check if it crosses page boundary
  size_t len = (addr + 8) - page_start;
  // len is now offset + size. If offset is near end of page, we might need 2
  // pages. Actually mprotect expects length.

  // Simpler way:
  if (mprotect((void *)page_start, len, PROT_READ | PROT_WRITE | PROT_EXEC) !=
      0) {
    CCore::g_instance->error(
        "Could not change protection for the '{}' virtual function",
        this->name_);
    return this->status_;
  }

  *reinterpret_cast<uint64_t *>(this->original_address_) = this->hk_address_;

  // Restore? We don't know original flags easily on Linux without parsing
  // /proc/self/maps. For vtables, they are usually READONLY (Relro). Since we
  // are hooking, leaving it writable is probably fine or we just leave it R+E.
  // Let's restore to PROT_READ | PROT_EXEC.
  mprotect((void *)page_start, len, PROT_READ | PROT_EXEC);

#endif

  this->status_ = HOOKED;
  return this->status_;
}

CHook::Enum CVirtualFunctionHook::unhook() {
  if (this->status_ != HOOKED) {
    CCore::g_instance->debug("Attempted to unhook unhooked vfunc '{}' @ {:x}",
                             this->name_, this->original_address_);
    return this->status_;
  }

  CCore::g_instance->debug("Unhooking vfunc '{}' @ {:x}", this->name_,
                           this->original_address_);

#ifdef _WIN32
  DWORD old_protect;
  if (!VirtualProtect(reinterpret_cast<LPVOID>(this->original_address_), 8,
                      PAGE_EXECUTE_READWRITE, &old_protect)) {
    CCore::g_instance->error(
        "Could not change protection for unhooking the '{}' virtual function",
        this->name_);
    return this->status_;
  }

  *reinterpret_cast<uint64_t *>(this->original_address_) = this->original_fn_;
  VirtualProtect(reinterpret_cast<LPVOID>(this->original_address_), 8,
                 old_protect, nullptr);
#else
  size_t page_size = sysconf(_SC_PAGESIZE);
  uintptr_t addr = this->original_address_;
  uintptr_t page_start = addr & ~(page_size - 1);
  size_t len = (addr + 8) - page_start;

  if (mprotect((void *)page_start, len, PROT_READ | PROT_WRITE | PROT_EXEC) !=
      0) {
    CCore::g_instance->error(
        "Could not change protection for unhooking the '{}' virtual function",
        this->name_);
    return this->status_;
  }

  *reinterpret_cast<uint64_t *>(this->original_address_) = this->original_fn_;

  mprotect((void *)page_start, len, PROT_READ | PROT_EXEC);
#endif

  this->status_ = UNHOOKED;
  return this->status_;
}
} // namespace ets2_la_plugin
