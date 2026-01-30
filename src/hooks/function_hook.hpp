#pragma once
#include "hook.hpp"

#include <utility>

#include <subhook.h>

namespace ets2_la_plugin {
class CFunctionHook : public CHook {
private:
  subhook_t subhook_ = nullptr;

public:
  CFunctionHook(std::string name, const uint64_t original_address,
                const uint64_t hk_address)
      : CHook(std::move(name), original_address, hk_address) {}

  ~CFunctionHook() override;

  Enum hook() override;
  Enum create();
  Enum remove();
  Enum unhook() override;
};
} // namespace ets2_la_plugin
