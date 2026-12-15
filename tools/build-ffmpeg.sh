#!/usr/bin/env bash
# GPL-3.0-only. Build-time only. The installed player uses the four native DLLs.
set -euo pipefail
export PATH="$PATH:/usr/bin"
src="$(cygpath -au "$1")"
sdk="$(cygpath -au "$2")"
helpers="$(cygpath -au "$3")"
# FFmpeg's build system invokes link.exe by name. Keep MSVC ahead of MSYS coreutils.
export PATH="$(dirname "$(command -v cl)"):$helpers:/usr/bin:$PATH"
if [[ "$(command -v link)" == /usr/bin/* ]]; then
    echo 'Use an x64 Visual Studio developer shell.' >&2
    exit 1
fi
export LC_ALL=C
mkdir -p "$sdk" "$sdk-obj"
cd "$sdk-obj"
# MSVC mode uses GNU make, bash and coreutils from MSYS2. No MSYS code is linked.
if [[ ! -f ffbuild/config.mak ]]; then
    bash "$src/configure" \
        --prefix="$sdk" --toolchain=msvc --arch=x86_64 --target-os=win32 \
        --disable-autodetect --disable-x86asm --disable-debug \
        --disable-programs --disable-doc --disable-network --disable-everything \
        --disable-avdevice --disable-avfilter --disable-swscale \
        --disable-static --enable-shared --disable-symver \
        --enable-avcodec --enable-avformat --enable-swresample \
        --enable-decoder=aac,aac_fixed,opus,mp3float,flac,vorbis,alac,pcm_s16le,pcm_s24le,pcm_s32le,pcm_f32le \
        --enable-demuxer=mov,matroska,mp3,aac,ogg,flac,wav \
        --enable-parser=aac,mpegaudio,opus,flac,vorbis
fi
make -j"${PIXEL_BUILD_JOBS:-6}"
make install-libs install-headers
