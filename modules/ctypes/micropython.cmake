# CMake integration for the MicroPython "ctypes" user C module.

add_library(usermod_ctypes INTERFACE)

target_sources(usermod_ctypes INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/ctypes_mp.c
)

target_include_directories(usermod_ctypes INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}
)

target_link_libraries(usermod INTERFACE usermod_ctypes)
