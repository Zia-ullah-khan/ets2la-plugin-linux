#ifdef _WIN32
#include <Windows.h>
#endif

#include <scssdk_telemetry.h>
#include "scssdk.h"

#include "./core.hpp"

thread_local std::unique_ptr<ets2_la_plugin::CCore> g_core;

// Cross-platform export macro
#ifdef _WIN32
#define SCS_PLUGIN_EXPORT __declspec(dllexport)
#else
#define SCS_PLUGIN_EXPORT __attribute__((visibility("default")))
#endif

extern "C" SCS_PLUGIN_EXPORT SCSAPI_RESULT scs_telemetry_init(const scs_u32_t version, const scs_telemetry_init_params_t* const params)
{
    auto* init_params = static_cast<const scs_telemetry_init_params_v100_t*>(params);
    g_core = std::make_unique<ets2_la_plugin::CCore>(init_params);

    if (!g_core->init())
    {
        return SCS_RESULT_generic_error;
    }

    return SCS_RESULT_ok;
}

extern "C" SCS_PLUGIN_EXPORT SCSAPI_VOID scs_telemetry_shutdown(void)
{
    if (g_core != nullptr)
    {
        g_core.reset();
    }
}

#ifdef _WIN32
BOOL WINAPI DllMain(HMODULE module, DWORD reason_for_call, LPVOID reserved)
{
    return TRUE;
}
#endif
