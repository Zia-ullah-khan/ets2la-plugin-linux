#pragma once

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

using PlatformHandle = HANDLE;
using PlatformSocket = SOCKET;

#elif defined(__linux__)
#include <cstdint>
#include <dlfcn.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

using PlatformHandle = int;
using DWORD = uint32_t;
using BOOL = int;
using LPVOID = void *;
using LPCVOID = const void *;
using HMODULE = void *;

#define INVALID_HANDLE_VALUE (-1)
#define MAX_PATH 260

// VirtualProtect flags emulation
#define PAGE_EXECUTE_READWRITE (PROT_READ | PROT_WRITE | PROT_EXEC)
#endif
