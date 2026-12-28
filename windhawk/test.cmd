@echo off
setlocal
cd /d "%~dp0.."
if not exist out\shell mkdir out\shell
where cl.exe >nul 2>&1 || call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cl /nologo /EHsc /std:c++20 /DUNICODE /D_UNICODE /DNOMINMAX /utf-8 /I src tests\taskbar.cpp /Foout\shell\taskbar-test.obj /Feout\shell\taskbar-test.exe /link user32.lib advapi32.lib ole32.lib dcomp.lib dxgi.lib d3d11.lib d2d1.lib dwrite.lib windowscodecs.lib || exit /b 1
cl /nologo /bigobj /EHsc /std:c++20 /DUNICODE /D_UNICODE /DNOMINMAX /utf-8 /I src tests\taskbar-xaml.cpp /Foout\shell\taskbar-xaml.obj /Feout\shell\taskbar-xaml.exe /link /MANIFEST:EMBED /MANIFESTINPUT:tests\taskbar-xaml.manifest windowsapp.lib user32.lib advapi32.lib ole32.lib dcomp.lib comctl32.lib || exit /b 1
out\shell\taskbar-test.exe
