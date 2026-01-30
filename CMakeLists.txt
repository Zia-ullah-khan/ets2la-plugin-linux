cmake_minimum_required(VERSION 3.15)

set(PLUGIN_VERSION_MAJOR 1)
set(PLUGIN_VERSION_MINOR 57)
set(PLUGIN_VERSION_PATCH 0)

set(GAME_VERSION_MAJOR 1)
set(GAME_VERSION_MINOR 57)
set(GAME_VERSION_PATCH x)

project(ets2_la_plugin VERSION ${PLUGIN_VERSION_MAJOR}.${PLUGIN_VERSION_MINOR}.${PLUGIN_VERSION_PATCH})

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# Add vendor subdirectories first so targets are available
add_subdirectory(vendor)

# Collect source files
file(GLOB_RECURSE ${CMAKE_PROJECT_NAME}-src src/*.hpp src/*.cpp)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/version.hpp.in
    ${CMAKE_CURRENT_SOURCE_DIR}/src/version.hpp
)

# Create the shared library target
add_library(${CMAKE_PROJECT_NAME} SHARED ${${CMAKE_PROJECT_NAME}-src})

# Set include directories (applies to all platforms)
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE src vendor/scs_sdk/include vendor/minhook/include vendor/subhook)

if(WIN32)
    target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE ETS2LA_PLUGIN_EXPORTS UNICODE _UNICODE)
    set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE fmt::fmt-header-only minhook subhook)
    configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/version.rc.in
        ${CMAKE_CURRENT_BINARY_DIR}/version.rc
    )
    target_sources(${CMAKE_PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/version.rc)
elseif(UNIX)
    target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE ETS2LA_PLUGIN_EXPORTS)
    target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE fmt::fmt-header-only subhook dl rt pthread)
    set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINES_HIDDEN ON
    )
endif()
