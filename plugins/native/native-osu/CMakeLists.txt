# Build Realm storage only. The worker owns no player UI or managed runtime.
set(hash c1c412319eeff021e98baf1a3857a1f8b330990b3052dcb8ca06ee7f3cc72896)
yada_source(realm-core-20.1.2.tar.gz "${hash}" "https://codeload.github.com/realm/realm-core/tar.gz/refs/tags/v20.1.2")
FetchContent_Declare(yada_realm URL "${YADA_SOURCE_CACHE}/realm-core-20.1.2.tar.gz"
    URL_HASH "SHA256=${hash}" SOURCE_SUBDIR unused)
FetchContent_MakeAvailable(yada_realm)
# Realm's release archive omits its pinned upstream submodule.
set(sub_hash 5d102d219a8054784d2b92d9816303e6f3dd6d5f102000b0df3bfe2583f298ca)
yada_source(realm-sha2-0e9aebf.tar.gz "${sub_hash}" "https://codeload.github.com/kalven/sha-2/tar.gz/0e9aebf34101c6aa89355fd76ac9cd886735dee1")
FetchContent_Declare(yada_realm_sha2 URL "${YADA_SOURCE_CACHE}/realm-sha2-0e9aebf.tar.gz"
    URL_HASH "SHA256=${sub_hash}" SOURCE_SUBDIR unused)
FetchContent_MakeAvailable(yada_realm_sha2)
file(COPY "${yada_realm_sha2_SOURCE_DIR}/" DESTINATION "${yada_realm_SOURCE_DIR}/src/external/sha-2")
set(REALM_BUILD_LIB_ONLY ON)
set(REALM_ENABLE_ENCRYPTION OFF)
set(REALM_ENABLE_GEOSPATIAL OFF)
set(REALM_VERSION 20.1.2)
set(CMAKE_CXX_STANDARD 17)
add_subdirectory("${yada_realm_SOURCE_DIR}" "${yada_realm_BINARY_DIR}" EXCLUDE_FROM_ALL)
set(CMAKE_CXX_STANDARD 23)
add_library(YadaOsuModule MODULE plugin.cpp)
target_include_directories(YadaOsuModule PRIVATE ../../sdk)
add_executable(YadaOsu index.cpp)
add_executable(YadaPulse worker.cpp)
target_compile_options(YadaPulse PRIVATE /EHsc /utf-8 /permissive-)
target_compile_definitions(YadaPulse PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE _WIN32_WINNT=0x0A00)
target_compile_options(YadaOsu PRIVATE /EHsc /utf-8 /permissive-)
target_compile_definitions(YadaOsu PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_link_libraries(YadaOsu PRIVATE Realm::Storage nlohmann_json::nlohmann_json shell32 advapi32 ole32)
set(pack "${YADA_OUTPUT_DIR}/plugins/native-osu")
set_target_properties(YadaOsuModule PROPERTIES OUTPUT_NAME plugin RUNTIME_OUTPUT_DIRECTORY "${pack}" LIBRARY_OUTPUT_DIRECTORY "${pack}")
set_target_properties(YadaOsu YadaPulse PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${pack}")
find_program(OSU_CARGO cargo REQUIRED)
set(aria_dir "${PROJECT_SOURCE_DIR}/src/osu/aria")
set(aria_build "${CMAKE_BINARY_DIR}/aria-target")
add_custom_command(OUTPUT "${pack}/pulse_aria.dll"
    COMMAND "${OSU_CARGO}" build --manifest-path "${aria_dir}/Cargo.toml"
            --locked --lib --release --target-dir "${aria_build}" --jobs 5
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${pack}"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${aria_build}/release/pulse_aria.dll" "${pack}/pulse_aria.dll"
    DEPENDS "${aria_dir}/Cargo.toml" "${aria_dir}/Cargo.lock" "${aria_dir}/src/lib.rs" VERBATIM)
set(archive "${CMAKE_BINARY_DIR}/packages/osu-plugin.zip")
add_custom_command(OUTPUT "${archive}" "${pack}/plugin.json"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_BINARY_DIR}/packages"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/plugin.json" "${pack}/plugin.json"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${yada_realm_SOURCE_DIR}/LICENSE" "${pack}/Realm-LICENSE"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${yada_realm_SOURCE_DIR}/THIRD-PARTY-NOTICES" "${pack}/Realm-NOTICES"
    COMMAND "${CMAKE_COMMAND}" -E tar cf "${archive}" --format=zip --
        plugins/native-osu/plugin.dll plugins/native-osu/YadaOsu.exe plugins/native-osu/YadaPulse.exe plugins/native-osu/pulse_aria.dll plugins/native-osu/plugin.json
        plugins/native-osu/Realm-LICENSE plugins/native-osu/Realm-NOTICES
    WORKING_DIRECTORY "${YADA_OUTPUT_DIR}"
    DEPENDS YadaOsu YadaPulse YadaOsuModule "${pack}/pulse_aria.dll" plugin.json VERBATIM)
add_custom_target(osu_plugin ALL DEPENDS "${archive}" "${pack}/plugin.json")
# Include the upstream notices in Settings > About with other Full licenses.
set(YADA_REALM_NOTICES "${yada_realm_SOURCE_DIR}/LICENSE" "${yada_realm_SOURCE_DIR}/THIRD-PARTY-NOTICES" PARENT_SCOPE)
