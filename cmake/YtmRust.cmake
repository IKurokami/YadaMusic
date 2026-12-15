find_program(CARGO_EXECUTABLE cargo REQUIRED)
set(ytm_dir "${PROJECT_SOURCE_DIR}/backend")
file(GLOB ytm_sources CONFIGURE_DEPENDS "${ytm_dir}/src/*.rs")
set(ytm_lib "${CMAKE_BINARY_DIR}/cargo/release/pixel_ytm.lib")
add_custom_command(OUTPUT "${ytm_lib}"
    COMMAND "${CMAKE_COMMAND}" -E env "RUSTFLAGS=-C target-feature=+crt-static"
        "CARGO_TARGET_DIR=${CMAKE_BINARY_DIR}/cargo" "${CARGO_EXECUTABLE}"
        build --locked --release --manifest-path "${ytm_dir}/Cargo.toml"
    DEPENDS ${ytm_sources} "${ytm_dir}/Cargo.toml" "${ytm_dir}/Cargo.lock" VERBATIM)
add_custom_target(ytm_rust_build DEPENDS "${ytm_lib}")
add_library(ytm_rust STATIC IMPORTED)
set_target_properties(ytm_rust PROPERTIES IMPORTED_LOCATION "${ytm_lib}")
add_dependencies(ytm_rust ytm_rust_build)
target_link_libraries(playback PRIVATE ytm_rust ntdll userenv bcrypt ws2_32)
target_link_libraries(innertube PRIVATE ytm_rust ntdll userenv bcrypt ws2_32)

