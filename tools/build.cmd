@echo off
setlocal
cd /d "%~dp0\.."
for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS exit /b 1
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cmake -S . -B out -G Ninja -DCMAKE_BUILD_TYPE=Release -DPIXEL_LYRIC_EFFECTS=OFF %* || exit /b 1
cmake --build out --parallel 8 || exit /b 1
ctest --test-dir out --output-on-failure || exit /b 1
cmake --build out --target portable || exit /b 1
