# Thin loader, activated for YouTube Music sign-in and the provider’s verification page.
set(webview_sdk "microsoft.web.webview2.1.0.4370.26.nupkg")
yada_source("${webview_sdk}" 1c0dacac84b70109b3fd42f90c53a0ba942abc3a87590d7a4e0ccd86e4a06cf4
    "https://api.nuget.org/v3-flatcontainer/microsoft.web.webview2/1.0.4370.26/${webview_sdk}")
set(webview_root "${CMAKE_BINARY_DIR}/webview2-sdk")
file(ARCHIVE_EXTRACT INPUT "${YADA_SOURCE_CACHE}/${webview_sdk}" DESTINATION "${webview_root}"
    PATTERNS "build/native/include/WebView2.h" "build/native/include/WebView2EnvironmentOptions.h" "build/native/x64/WebView2LoaderStatic.lib" "LICENSE.txt" "NOTICE.txt")
add_library(music_site STATIC src/ui/music_site.cpp src/ui/portato.cpp)
target_include_directories(music_site PUBLIC src)
target_include_directories(music_site SYSTEM PRIVATE "${webview_root}/build/native/include")
target_link_libraries(music_site PRIVATE "${webview_root}/build/native/x64/WebView2LoaderStatic.lib"
    ole32 oleaut32 user32 gdi32 shlwapi shell32 version advapi32)
