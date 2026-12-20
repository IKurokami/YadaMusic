# Check the actual ZIP before CPack publishes it, including after a Full build.
foreach(zip IN LISTS CPACK_PACKAGE_FILES)
    execute_process(COMMAND "${CMAKE_COMMAND}" -E tar tf "${zip}"
        OUTPUT_VARIABLE entries COMMAND_ERROR_IS_FATAL ANY)
    if(entries MATCHES "/(lyrics/|Furifont|JIZURA-|Lyric-rendering[.]md|LYRICS[.]md)")
        message(FATAL_ERROR "Effect resources found in Lite package: ${zip}")
    endif()
endforeach()
