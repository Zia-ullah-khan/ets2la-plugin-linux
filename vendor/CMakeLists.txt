add_subdirectory(fmt)
add_subdirectory(subhook)

# minhook is Windows-only
if(WIN32)
    add_subdirectory(minhook)
endif()
