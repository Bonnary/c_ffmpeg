cmake_minimum_required(VERSION 3.20)
project(ffmpeg_c_example C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Location of the prebuilt FFmpeg archives that live in this repository.
set(FFMPEG_ROOT "${CMAKE_SOURCE_DIR}/ffmpeg-library" CACHE PATH "Root of prebuilt FFmpeg bundles")
# Select the platform-specific subfolder inside ffmpeg-library (can be overridden via CMake cache).
set(FFMPEG_PLATFORM "windows-x86_64" CACHE STRING "Select prebuilt FFmpeg platform: windows-x86_64 | linux-x86_64 | android-arm64")

add_executable(ffmpeg_app main.c)

set(FFMPEG_INCLUDE_DIR "${FFMPEG_ROOT}/${FFMPEG_PLATFORM}/include")

if(MSVC)
    # MSVC builds expect the import libraries (.lib) that ship next to the DLLs.
    set(FFMPEG_LIBRARY_DIR "${FFMPEG_ROOT}/${FFMPEG_PLATFORM}/bin")
else()
    # MinGW/Clang/other toolchains typically use the import/static archives (.a).
    set(FFMPEG_LIBRARY_DIR "${FFMPEG_ROOT}/${FFMPEG_PLATFORM}/lib")
endif()

if(NOT EXISTS "${FFMPEG_INCLUDE_DIR}")
    message(FATAL_ERROR "FFmpeg headers not found in ${FFMPEG_INCLUDE_DIR}. Check FFMPEG_PLATFORM/FFMPEG_ROOT.")
endif()
if(NOT EXISTS "${FFMPEG_LIBRARY_DIR}")
    message(FATAL_ERROR "FFmpeg libs not found in ${FFMPEG_LIBRARY_DIR}. Check FFMPEG_PLATFORM/FFMPEG_ROOT.")
endif()

message(STATUS "Using FFmpeg from ${FFMPEG_PLATFORM}")

# Headers
target_include_directories(ffmpeg_app PRIVATE "${FFMPEG_INCLUDE_DIR}")
# Linker search path
target_link_directories(ffmpeg_app PRIVATE "${FFMPEG_LIBRARY_DIR}")

set(FFMPEG_COMPONENT_LIBS
    avformat
    avcodec
    avutil
    swscale
    swresample
    avfilter
    avdevice
)

target_link_libraries(ffmpeg_app PRIVATE ${FFMPEG_COMPONENT_LIBS})

if(WIN32)
    # Make sure FFmpeg DLLs end up next to the executable for easy runtime testing.
    add_custom_command(TARGET ffmpeg_app POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${FFMPEG_ROOT}/${FFMPEG_PLATFORM}/bin"
                "$<TARGET_FILE_DIR:ffmpeg_app>")
endif()

# Extra system dependencies that FFmpeg may expect on Windows/MSVC.
if(MSVC)
    target_link_libraries(ffmpeg_app PRIVATE ws2_32 Bcrypt Secur32 Strmiids Mfplat Mfuuid)
endif()
