project(subhook LANGUAGES C)

add_library(subhook STATIC subhook.c)

target_include_directories(subhook PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

if(UNIX)
    target_link_libraries(subhook PUBLIC dl pthread)
    set_target_properties(subhook PROPERTIES POSITION_INDEPENDENT_CODE ON)
endif()
