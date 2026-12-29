@echo off
setlocal
rem Run from the repository root in a VS x64 developer shell.
rem Usage: plugins\native\build-social.cmd JSON_INCLUDE_DIR OUTPUT_DIR
if "%~2"=="" exit /b 2
for %%P in (native-youtube-comments native-discord) do (
    if not exist "%~2\%%P" mkdir "%~2\%%P"
    copy /y "licenses\nlohmann-json-MIT.txt" "%~2\%%P\" >nul || exit /b 1
    cl /nologo /std:c++20 /O2 /EHsc /MT /LD /utf-8 /permissive- /DNOMINMAX /DWIN32_LEAN_AND_MEAN /Iplugins\sdk /I"%~1" "plugins\native\%%P\plugin.cpp" /Fo:"%~2\%%P\plugin.obj" /Fe:"%~2\%%P\plugin.dll" /link winhttp.lib /IMPLIB:"%~2\%%P\plugin.lib" || exit /b 1
)
