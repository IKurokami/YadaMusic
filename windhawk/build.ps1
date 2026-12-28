param(
    [string]$Windhawk = "$env:ProgramFiles\Windhawk",
    [string]$OutDir = "$PSScriptRoot\..\out\shell",
    [switch]$SourceOnly,
    [string]$FormatStyle
)
$ErrorActionPreference = 'Stop'
[void][IO.Directory]::CreateDirectory($OutDir)
$source = [IO.File]::ReadAllText("$PSScriptRoot\yadamusic-taskbar.wh.cpp")
$slot = [IO.File]::ReadAllText("$PSScriptRoot\slot.h").Replace('#pragma once','')
$source = $source.Replace('#include "slot.h"',$slot)
$wire = [IO.File]::ReadAllText("$PSScriptRoot\..\src\taskbar\protocol.h").Replace('#pragma once','')
$file = Join-Path $OutDir 'yadamusic-taskbar.wh.cpp'
$standalone = $source.Replace('#include "../src/taskbar/protocol.h"',$wire)
$standalone = $standalone -replace '(?m)^(// SPDX-License-Identifier: GPL-3.0-only\s*)+', "// SPDX-License-Identifier: GPL-3.0-only`n"
[IO.File]::WriteAllText($file,$standalone,[Text.UTF8Encoding]::new($false))
if ($FormatStyle) {
    $firstLine = (Select-String -LiteralPath $file -SimpleMatch '// SPDX-License-Identifier' | Select-Object -First 1).LineNumber
    $lastLine = [IO.File]::ReadAllLines($file).Length
    & clang-format "--lines=$firstLine`:$lastLine" "--style=file:$((Resolve-Path -LiteralPath $FormatStyle).Path)" --sort-includes=0 -i $file
    if ($LASTEXITCODE) { throw 'Formatting standalone mod failed' }
}
Write-Output "Standalone source $file"
if ($SourceOnly) { return }
$compiler = "$Windhawk\Compiler\bin\clang++.exe"
$lib = Get-ChildItem "$Windhawk\Engine\*\64\windhawk.lib" | Sort-Object LastWriteTime -Descending | Select-Object -First 1
if (!$lib) {throw 'Windhawk x64 engine not found'}
$options = [regex]::Match($source,'@compilerOptions +([^\r\n]+)').Groups[1].Value.Split(' ')
$version = [regex]::Match($source,'@version +([0-9.]+)').Groups[1].Value
$options += '-DWH_MOD_ID=L"yadamusic-taskbar"',('-DWH_MOD_VERSION=L"'+$version+'"')
& $compiler -std=c++23 -target x86_64-w64-mingw32 -DUNICODE -D_UNICODE -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -D_WIN32_IE=0x0A00 -DNTDDI_VERSION=0x0A000008 -D__USE_MINGW_ANSI_STDIO=0 -DWH_MOD -include windhawk_api.h -O2 -shared -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers -Wno-cast-function-type-mismatch $file $lib.FullName @options -o "$OutDir\yadamusic-taskbar.dll"
if ($LASTEXITCODE) {throw 'Windhawk compilation failed'}
Write-Output "Windhawk x64 build $OutDir\yadamusic-taskbar.dll"
