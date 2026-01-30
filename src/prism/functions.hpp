#pragma once

#include <cstdint>

// __fastcall is a Windows-specific calling convention
#ifdef _WIN32
#define PRISM_CALL __fastcall
#else
#define PRISM_CALL
#endif

namespace ets2_la_plugin
{
    struct float3_t;

    namespace prism
    {
        class game_physics_vehicle_u;
        class vehicle_wheel_steering_data_t;

        using game_physics_vehicle_u_steering_advance_fn = uint64_t PRISM_CALL(game_physics_vehicle_u*);
        using set_individual_steering_fn = void PRISM_CALL(vehicle_wheel_steering_data_t*, float);
    }
}
