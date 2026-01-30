#pragma once
#include <cstdint>

#ifdef _WIN32
#include <Windows.h>
#else
#include <dlfcn.h>
#include <elf.h>
#include <fstream>
#include <link.h>
#include <string>
#endif

#include "memory_scan.hpp"

namespace ets2_la_plugin::memory
{
#ifdef _WIN32
    inline uintptr_t get_module_base()
    {
        return reinterpret_cast<uintptr_t>(GetModuleHandle(nullptr));
    }

    inline uint32_t get_module_size(uintptr_t base)
    {
        const auto header = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        const auto nt_header = reinterpret_cast<const IMAGE_NT_HEADERS64*>(
            reinterpret_cast<const uint8_t*>(header) + header->e_lfanew);
        return nt_header->OptionalHeader.SizeOfImage;
    }
#else
    inline uintptr_t get_module_base()
    {
        // Get the base address of the main executable
        Dl_info info;
        // Use a known function address to find module info
        // We use the address of this function itself
        if (dladdr(reinterpret_cast<void*>(&get_module_base), &info)) {
            // This gives us the shared library base, but we want the main exe
            // Read from /proc/self/maps for the main executable
        }

        // Parse /proc/self/maps to get the base address
        std::ifstream maps("/proc/self/maps");
        std::string line;
        if (std::getline(maps, line)) {
            // First line is typically the main executable
            size_t dash = line.find('-');
            if (dash != std::string::npos) {
                return std::stoull(line.substr(0, dash), nullptr, 16);
            }
        }
        return 0;
    }

    inline uint32_t get_module_size(uintptr_t base)
    {
        // Parse /proc/self/maps to calculate the size
        std::ifstream maps("/proc/self/maps");
        std::string line;
        uintptr_t start = 0;
        uintptr_t end = 0;

        while (std::getline(maps, line)) {
            size_t dash = line.find('-');
            size_t space = line.find(' ', dash);
            if (dash != std::string::npos && space != std::string::npos) {
                uintptr_t seg_start = std::stoull(line.substr(0, dash), nullptr, 16);
                uintptr_t seg_end = std::stoull(line.substr(dash + 1, space - dash - 1), nullptr, 16);

                // Check if this segment belongs to the main executable
                // (typically the first few segments with r-x, r--, rw- permissions)
                if (seg_start == base || (start != 0 && seg_start == end)) {
                    if (start == 0) start = seg_start;
                    end = seg_end;
                } else if (start != 0) {
                    break; // We've moved past the main executable segments
                }
            }
        }

        return static_cast<uint32_t>(end - start);
    }
#endif

    inline uint64_t get_address_for_pattern(const char* pattern, const uint64_t offset = 0)
    {
        thread_local static bool initialized = false;
        thread_local static uintptr_t game_base = 0;
        thread_local static uint32_t img_size = 0;

        if (!initialized)
        {
            game_base = get_module_base();
            if (game_base == 0) return 0;
            img_size = get_module_size(game_base);
            initialized = true;
        }

        const auto scan_result = pattern::scan(
            pattern,
            game_base,
            img_size);

        if (scan_result == 0) return 0;

        return scan_result + offset;
    }

    inline uint64_t get_address_from_offset(const uint64_t offset)
    {
#ifdef _WIN32
        return reinterpret_cast<uint64_t>(GetModuleHandle(nullptr)) + offset - 0x140000000;
#else
        return get_module_base() + offset;
#endif
    }

    template <class T>
    T* get_function_from_offset(const uint64_t offset)
    {
#ifdef _WIN32
        return reinterpret_cast<T*>(reinterpret_cast<uint64_t>(GetModuleHandle(nullptr)) + offset - 0x140000000);
#else
        return reinterpret_cast<T*>(get_module_base() + offset);
#endif
    }

    template <class T>
    T* get_function_from_pattern(const char* pattern, const uint64_t offset = 0)
    {
        const auto address = get_address_for_pattern(pattern, 0);

        if (address == 0)
        {
            return nullptr;
        }

        return reinterpret_cast<T*>(address + offset);
    }

    template <class T>
    T* get_vtable_function(const uint64_t vtable_address, const uint64_t offset)
    {
        return reinterpret_cast<T*>(*reinterpret_cast<uint64_t*>(vtable_address + offset * 0x08));
    }

    inline uint64_t as_offset(const uint64_t address)
    {
        return address - get_module_base();
    }
}
