# The catalog is data. Even an embedded Lua string containing C++ delimiters
# must never be able to terminate a literal or become part of a translation unit.
function(yada_plugin_resource name path)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/${path}")
    file(READ "${PROJECT_SOURCE_DIR}/${path}" bytes HEX)
    string(REGEX REPLACE "(..)" "0x\\1," bytes "${bytes}")
    set(${name} "${bytes}" PARENT_SCOPE)
endfunction()
# The desktop target only ships a signed, metadata-only Store directory.
# Changing the trusted signer also changes the fallback directory.
set(YADA_CATALOG "0x00,")
set(YADA_STORE_INDEX "" CACHE FILEPATH "Optional signed Store index for a custom signer")
if(YADA_STORE_INDEX)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${YADA_STORE_INDEX}")
    file(READ "${YADA_STORE_INDEX}" bytes HEX)
    string(REGEX REPLACE "(..)" "0x\\1," YADA_CATALOG "${bytes}")
elseif(YADA_STORE_PUBLIC_KEY STREQUAL official_key AND EXISTS "${PROJECT_SOURCE_DIR}/plugins/store-index.json")
    yada_plugin_resource(YADA_CATALOG plugins/store-index.json)
endif()
set(YADA_NATIVE_SOURCES "")
foreach(file yada.hpp yada_plugin.h yada_live.h yada_providers.h yada_mix_settings.h yada_catalog.h yada_catalog_json.h)
    yada_plugin_resource(data "plugins/sdk/${file}")
    string(APPEND YADA_NATIVE_SOURCES
        "    if(id == \"developer-sdk\") { static const unsigned char data[] = {${data}}; result->files.emplace(\"${file}\", std::string(reinterpret_cast<const char*>(data),sizeof(data))); }\n")
endforeach()

set(lua_sha 4f18ddae154e793e46eeab727c59ef1c0c0c2b744e7b94219710d76f530629ae)
yada_source("lua-5.4.8.tar.gz" "${lua_sha}" "https://www.lua.org/ftp/lua-5.4.8.tar.gz")
FetchContent_Declare(plugin_lua URL "${YADA_SOURCE_CACHE}/lua-5.4.8.tar.gz" URL_HASH "SHA256=${lua_sha}")
FetchContent_MakeAvailable(plugin_lua)
set(lua_dir "${plugin_lua_SOURCE_DIR}/src")
add_library(yada_lua STATIC)
foreach(file lapi lauxlib lbaselib lcode lctype ldebug ldo ldump lfunc lgc llex lmathlib
             lmem lobject lopcodes lparser lstate lstring lstrlib ltablib lutf8lib ltable ltm lundump lvm lzio)
    target_sources(yada_lua PRIVATE "${lua_dir}/${file}.c")
endforeach()
target_compile_definitions(yada_lua PRIVATE _CRT_SECURE_NO_WARNINGS)
target_include_directories(yada_lua PUBLIC "${lua_dir}")
