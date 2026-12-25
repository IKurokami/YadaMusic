file(MAKE_DIRECTORY "${OUT}")
foreach(track Sweep Pulse)
    if(track STREQUAL "Sweep")
        set(expr "0.14*sin(2*PI*(220*t+3*t*t))+0.035*sin(2*PI*931*t)")
    else()
        set(expr "0.09*sin(2*PI*440*t)*sin(PI*t)")
    endif()
    execute_process(COMMAND "${FFMPEG}" -loglevel error -nostdin -y -f lavfi
        -i "aevalsrc=${expr}:s=44100:d=83" -ac 2 -c:a aac -b:a 192k -movflags +faststart
        -metadata "artist=Test" -metadata "album=Diagnostics" -metadata "title=${track}" "${OUT}/${track}.m4a"
        COMMAND_ERROR_IS_FATAL ANY)
    file(WRITE "${OUT}/${track}.lrc" "[00:00.00]Start\n[00:22.00]<00:22.00>Second <00:22.65>marker<00:23.35>\n[00:22.00]Mốc thứ hai\n[01:10.00]End\n")
endforeach()

# Keep click tracks outside the folder scanned by library fixtures.
file(MAKE_DIRECTORY "${OUT}-beats")
execute_process(COMMAND "${FFMPEG}" -loglevel error -nostdin -y -f lavfi -i "anullsrc=r=44100:d=3"
    -metadata "LYRICS=[00:01.250]Embedded marker" -c:a flac "${OUT}-beats/tags.flac" COMMAND_ERROR_IS_FATAL ANY)
# Distinct center and side tones survive an Opus round trip. This fixture
# stays outside the library and never needs a capture device.
set(center "0.18*sin(2*PI*1100*t)")
set(side "0.08*sin(2*PI*550*t)")
execute_process(COMMAND "${FFMPEG}" -loglevel error -nostdin -y -f lavfi
    -i "aevalsrc=${center}+${side}|${center}-${side}:s=48000:d=16"
    -c:a pcm_s16le "${OUT}-beats/karaoke.wav" COMMAND_ERROR_IS_FATAL ANY)
foreach(bpm 120 122 140)
    execute_process(COMMAND "${FFMPEG}" -loglevel error -nostdin -y -f lavfi
        -i "aevalsrc=0.4*lt(mod(t+60/${bpm}-0.1\\,60/${bpm})\\,0.008)*sin(2*PI*1200*t):s=48000:d=16"
        -ac 2 -c:a pcm_s16le "${OUT}-beats/${bpm}.wav" COMMAND_ERROR_IS_FATAL ANY)
endforeach()
# Keep the short rhythm fixture outside the two-track playback library.
execute_process(COMMAND "${FFMPEG}" -loglevel error -nostdin -y -f lavfi
    -i "aevalsrc=0.3*sin(2*PI*220*t)*exp(-18*mod(t\\,0.5)):s=48000:d=6"
    -ac 2 -c:a pcm_s16le "${OUT}-rhythm.wav" COMMAND_ERROR_IS_FATAL ANY)
