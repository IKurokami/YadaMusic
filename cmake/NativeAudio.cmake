# Native Windows-only audio target. Runtime networking stays in StreamWindow.
pixel_source(miniaudio.h 6b376c7fbb1352ba1e0e432ab66069b335ea9405e45cb6c30b97ef0f3c9c3e0e
    "https://raw.githubusercontent.com/mackron/miniaudio/0.11.26/miniaudio.h")
configure_file("${PIXEL_SOURCE_CACHE}/miniaudio.h" "${PROJECT_BINARY_DIR}/include/miniaudio.h" COPYONLY)
add_library(miniaudio STATIC src/audio/miniaudio.c)
target_include_directories(miniaudio SYSTEM PUBLIC "${PROJECT_BINARY_DIR}/include")
target_compile_definitions(miniaudio PUBLIC MA_ENABLE_ONLY_SPECIFIC_BACKENDS MA_ENABLE_WASAPI
    MA_NO_DECODING MA_NO_ENCODING MA_NO_RESOURCE_MANAGER MA_NO_NODE_GRAPH MA_NO_ENGINE MA_NO_GENERATION)
target_link_libraries(miniaudio PRIVATE ole32 avrt)

# The host encodes one music stream for the whole listening room. Use the
# upstream library in both directions, independent of the FFmpeg decoder SDK.
set(opus_hash 6ffcb593207be92584df15b32466ed64bbec99109f007c82205f0194572411a1)
pixel_source(opus-1.6.1.tar.gz "${opus_hash}" "https://downloads.xiph.org/releases/opus/opus-1.6.1.tar.gz")
FetchContent_Declare(pixel_opus URL "${PIXEL_SOURCE_CACHE}/opus-1.6.1.tar.gz" URL_HASH "SHA256=${opus_hash}" EXCLUDE_FROM_ALL)
set(OPUS_INSTALL_PKG_CONFIG_MODULE OFF CACHE BOOL "" FORCE)
set(OPUS_INSTALL_CMAKE_CONFIG_MODULE OFF CACHE BOOL "" FORCE)
set(OPUS_STATIC_RUNTIME ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(pixel_opus)

# Only extract the DSP library. The example projects include symlinks that
# require extra privileges to unpack on Windows.
pixel_source(soundtouch-2.4.0.tar.gz 3dda3c9ab1e287f15028c010a66ab7145fa855dfa62763538f341e70b4d10abd
    "https://www.surina.net/soundtouch/soundtouch-2.4.0.tar.gz")
set(st_dir "${PROJECT_BINARY_DIR}/soundtouch-2.4.0")
file(ARCHIVE_EXTRACT INPUT "${PIXEL_SOURCE_CACHE}/soundtouch-2.4.0.tar.gz" DESTINATION "${st_dir}"
    PATTERNS "soundtouch/include/*" "soundtouch/source/SoundTouch/*" "soundtouch/COPYING.TXT")
file(GLOB st_sources "${st_dir}/soundtouch/source/SoundTouch/*.cpp")
add_library(soundtouch STATIC ${st_sources})
target_include_directories(soundtouch SYSTEM PUBLIC "${st_dir}/soundtouch/include")
target_compile_definitions(soundtouch PUBLIC SOUNDTOUCH_FLOAT_SAMPLES=1)

set(PIXEL_FFMPEG_ROOT "" CACHE PATH "Optional x64 MSVC shared FFmpeg 9.1 SDK")
function(pixel_build_ffmpeg out)
    if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
        message(FATAL_ERROR "Select the x64 MSVC toolchain")
    endif()
    set(recipe "${PROJECT_SOURCE_DIR}/tools/build-ffmpeg.sh")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${recipe}")
    file(SHA256 "${recipe}" hash)
    string(SUBSTRING "${hash}" 0 12 key)
    set(sdk "${PROJECT_SOURCE_DIR}/.tools/ffmpeg-9.1-${key}")
    set(${out} "${sdk}" PARENT_SCOPE)
    # A complete SDK can be used even after clearing source archives and
    # object files. Only fetch the large upstream release for a new SDK.
    set(ready TRUE)
    foreach(dll avformat-63 avcodec-63 swresample-7 avutil-61)
        string(REGEX REPLACE "-[0-9]+$" "" name "${dll}")
        if(NOT EXISTS "${sdk}/include/lib${name}/${name}.h" OR NOT EXISTS "${sdk}/bin/${name}.lib"
           OR NOT EXISTS "${sdk}/bin/${dll}.dll")
            set(ready FALSE)
        endif()
    endforeach()
    if(ready)
        return()
    endif()
    pixel_source(ffmpeg-9.1.tar.xz 1a4d394ae63d190a526cd052eb4415c156b5c5e2df37efab41a7de0b8fde2433
        "https://ffmpeg.org/releases/ffmpeg-9.1.tar.xz" 1800)
    find_program(PIXEL_MSYS_BASH bash.exe PATHS "C:/msys64/usr/bin" "$ENV{MSYS2_ROOT}/usr/bin"
                 NO_DEFAULT_PATH REQUIRED DOC "MSYS2 bash executable for building FFmpeg")
    set(make_pkg make-4.4.1-3-x86_64.pkg.tar.zst)
    set(diff_pkg diffutils-3.12-1-x86_64.pkg.tar.zst)
    pixel_source("${make_pkg}" af0bdba17f06fe037f0194069adaa31a8fe45f1a11381501896aea1fae37bd5d
        "https://repo.msys2.org/msys/x86_64/${make_pkg}")
    pixel_source("${diff_pkg}" 7902c8ce3d4dd69a0f5e98dc9d5c83c17b23314ba486169db57ef6e2835ce3b6
        "https://repo.msys2.org/msys/x86_64/${diff_pkg}")
    set(sources "${PROJECT_SOURCE_DIR}/.tools/audio-src")
    file(MAKE_DIRECTORY "${sources}")
    file(ARCHIVE_EXTRACT INPUT "${PIXEL_SOURCE_CACHE}/${make_pkg}" DESTINATION "${sources}" PATTERNS usr/bin/make.exe)
    file(ARCHIVE_EXTRACT INPUT "${PIXEL_SOURCE_CACHE}/${diff_pkg}" DESTINATION "${sources}" PATTERNS usr/bin/cmp.exe usr/bin/diff.exe)
    if(NOT EXISTS "${sources}/ffmpeg-9.1/configure")
        file(ARCHIVE_EXTRACT INPUT "${PIXEL_SOURCE_CACHE}/ffmpeg-9.1.tar.xz" DESTINATION "${sources}")
    endif()
    set(log "${PROJECT_BINARY_DIR}/ffmpeg.log")
    message(STATUS "Building the x64 FFmpeg audio libraries. Log at ${log}")
    execute_process(COMMAND "${PIXEL_MSYS_BASH}" --noprofile --norc "${recipe}"
        "${sources}/ffmpeg-9.1" "${sdk}" "${sources}/usr/bin"
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}" OUTPUT_FILE "${log}" ERROR_FILE "${log}" RESULT_VARIABLE status)
    if(NOT status EQUAL 0)
        message(FATAL_ERROR "FFmpeg build failed. See ${log}")
    endif()
endfunction()

set(ffmpeg_dir "${PIXEL_FFMPEG_ROOT}")
if(NOT ffmpeg_dir)
    pixel_build_ffmpeg(ffmpeg_dir)
endif()
add_library(pixel_ffmpeg INTERFACE)
target_include_directories(pixel_ffmpeg SYSTEM INTERFACE "${ffmpeg_dir}/include")
foreach(dll avformat-63 avcodec-63 swresample-7 avutil-61)
    string(REGEX REPLACE "-[0-9]+$" "" name "${dll}")
    find_library(import_lib NAMES "${name}" PATHS "${ffmpeg_dir}/bin" "${ffmpeg_dir}/lib" NO_DEFAULT_PATH REQUIRED NO_CACHE)
    target_link_libraries(pixel_ffmpeg INTERFACE "${import_lib}")
    unset(import_lib)
    set(path "${ffmpeg_dir}/bin/${dll}.dll")
    configure_file("${path}" "${PROJECT_BINARY_DIR}/${dll}.dll" COPYONLY)
    configure_file("${path}" "${PIXEL_OUTPUT_DIR}/${dll}.dll" COPYONLY)
    install(FILES "${path}" DESTINATION .)
endforeach()
