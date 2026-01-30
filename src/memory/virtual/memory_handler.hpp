#pragma once

#include "platform_utils.hpp"
#include "scssdk_telemetry.h"
#include "fmt/core.h"
#include <array>
#include <string>

namespace ets2_la_plugin {
struct InputMemData;
struct CameraMemData;
struct TrafficMemData;
struct SemaphoreMemData;
struct RouteMemData;

class CMemoryHandler {
private:
  PlatformHandle input_h_map_file;
  PlatformHandle camera_h_map_file;
  PlatformHandle traffic_h_map_file;
  PlatformHandle semaphore_h_map_file;
  PlatformHandle route_h_map_file;

#ifdef _WIN32
  const wchar_t *input_mem_name = L"Local\\ETS2LAPluginInput";
  const wchar_t *camera_mem_name = L"Local\\ETS2LACameraProps";
  const wchar_t *traffic_mem_name = L"Local\\ETS2LATraffic";
  const wchar_t *semaphore_mem_name = L"Local\\ETS2LASemaphore";
  const wchar_t *route_mem_name = L"Local\\ETS2LARoute";
#else
  const char *input_mem_name = "/ETS2LAPluginInput";
  const char *camera_mem_name = "/ETS2LACameraProps";
  const char *traffic_mem_name = "/ETS2LATraffic";
  const char *semaphore_mem_name = "/ETS2LASemaphore";
  const char *route_mem_name = "/ETS2LARoute";
#endif

  scs_log_t scs_log_;

public:
  CMemoryHandler(scs_log_t scs_log);
  ~CMemoryHandler();

  bool init();
  void destroy();

  // Generic initialize
#ifdef _WIN32
  void initialize_memory_file(wchar_t *file_name, wchar_t *format,
                              PlatformHandle &output_h_map_file) const;
#else
  void initialize_memory_file(const char *file_name, const char *format,
                              PlatformHandle &output_h_map_file) const;
#endif

  // Specific initializers
  void create_traffic_memory() const;
  void create_semaphore_memory() const;
  void create_route_memory() const;

  // read/write
  InputMemData read_input_mem() const;
  void write_camera_mem(const CameraMemData data) const;
  void write_traffic_mem(const TrafficMemData data) const;
  void write_semaphore_mem(const SemaphoreMemData data) const;
  void write_route_mem(const RouteMemData data) const;

  // Logging
  template <class... T> void debug(const char *fmt_s, T &&...args) const {
#ifdef _DEBUG
    scs_log_(0, fmt::vformat(std::string("[ets2_la_plugin][CMemoryHandler] ") +
                                 fmt_s,
                             fmt::make_format_args(args...))
                    .c_str());
#endif
  }

  template <class... T> void info(const char *fmt_s, T &&...args) const {
    scs_log_(0, fmt::vformat(std::string("[ets2_la_plugin][CMemoryHandler] ") +
                                 fmt_s,
                             fmt::make_format_args(args...))
                    .c_str());
  }

  template <class... T> void warning(const char *fmt_s, T &&...args) const {
    scs_log_(1, fmt::vformat(std::string("[ets2_la_plugin][CMemoryHandler] ") +
                                 fmt_s,
                             fmt::make_format_args(args...))
                    .c_str());
  }

  template <class... T> void error(const char *fmt_s, T &&...args) const {
    scs_log_(2, fmt::vformat(std::string("[ets2_la_plugin][CMemoryHandler] ") +
                                 fmt_s,
                             fmt::make_format_args(args...))
                    .c_str());
  }
};
} // namespace ets2_la_plugin