cmake_minimum_required(VERSION 3.28)
project(promatte_release_sdk LANGUAGES NONE)

# Use headers and the shipped library from the same official OBS release.
# Rebuilding libobs itself is unnecessary for a third-party plugin.
foreach(required OBS_SOURCE_DIR OBS_LIBRARY)
    if(NOT EXISTS "${${required}}")
        message(FATAL_ERROR "${required} must name an existing path")
    endif()
endforeach()
find_path(SIMDE_INCLUDE_DIR simde/x86/sse2.h HINTS /opt/homebrew/include /usr/local/include REQUIRED)
file(READ "${OBS_SOURCE_DIR}/libobs/obs-config.h" _version)
if(NOT _version MATCHES "LIBOBS_API_MAJOR_VER 33")
    message(FATAL_ERROR "The release SDK requires OBS 33 headers")
endif()
set(OBS_DATA_PATH "share/obs")
set(OBS_PLUGIN_PATH "lib/obs-plugins")
set(OBS_PLUGIN_DESTINATION "lib/obs-plugins")
set(OBS_RELEASE_CANDIDATE 0)
set(OBS_BETA 0)
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/include")
configure_file("${OBS_SOURCE_DIR}/libobs/obsconfig.h.in"
               "${CMAKE_BINARY_DIR}/include/obsconfig.h")
configure_file(libobsConfig.cmake.in libobsConfig.cmake @ONLY)
