param(
    [Parameter(Mandatory)][string]$Build,
    [Parameter(Mandatory)][string]$CMake,
    [Parameter(Mandatory)][string]$Launcher,
    [Parameter(Mandatory)][ValidateSet('Full','Lite')][string]$Edition,
    [Parameter(Mandatory)][string]$Version,
    [switch]$Sandbox
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$work = Join-Path $Build "setup-$([guid]::NewGuid())"
$payload = Join-Path $work 'payload'
$out = Join-Path $root "dist\windows\v$Version"
if ($Sandbox) { $out = Join-Path $Build 'sandbox' }
$pf = [Environment]::GetFolderPath('ProgramFilesX86')
$iscc = @("$env:LOCALAPPDATA\Programs\Inno Setup 6\ISCC.exe",
          "$pf\Inno Setup 6\ISCC.exe") | Where-Object { Test-Path $_ } | Select-Object -First 1
if (!$iscc) { throw 'Install Inno Setup 6 to build Windows installers.' }
$vswhere = "$pf\Microsoft Visual Studio\Installer\vswhere.exe"
$csc = & $vswhere -latest -products * -find 'MSBuild\**\Bin\Roslyn\csc.exe' | Select-Object -First 1
if (!$csc) { throw 'Install the Roslyn compiler in Visual Studio Build Tools.' }
. "$PSScriptRoot\key.ps1"
try {
    & $CMake --install $Build --prefix $payload
    if ($LASTEXITCODE) { throw 'CMake install failed.' }
    $info = (Get-Item "$payload\YadaMusic.exe").VersionInfo
    if ($info.FileDescription -ne "YadaMusic $Edition" -or $info.ProductVersion -ne $Version) {
        throw 'The player version/edition does not match the installer.'
    }
    foreach ($asset in 'pulse_aria.dll','OsuIndex.exe','YadaSing.exe','assets\lyrics','assets\FurifontSansVF.ttf') {
        if ((Test-Path "$payload\$asset") -ne ($Edition -eq 'Full')) { throw "Wrong edition asset: $asset" }
    }
    $compilerArgs = @('/nologo','/deterministic','/target:winexe','/platform:x64','/optimize+',
        "/define:$($Edition.ToUpperInvariant())", "/resource:$PSScriptRoot\public.xml,public.xml",
        "/out:$payload\YadaUpdate.exe", '/reference:System.Windows.Forms.dll', "$PSScriptRoot\Update.cs")
    & $csc @compilerArgs
    if ($LASTEXITCODE) { throw 'Updater compilation failed.' }
    # Standalone csc does not emit a target framework attribute. Opt into
    # modern system TLS defaults for the .NET Framework network stack.
    Copy-Item -LiteralPath "$PSScriptRoot\YadaUpdate.exe.config" -Destination $payload
    [IO.File]::WriteAllText("$work\active.txt",$Version)
    [IO.File]::WriteAllText("$work\edition.txt",$Edition)
    $null = [IO.Directory]::CreateDirectory($out)
    $options = @("/DEdition=$Edition","/DVersion=$Version","/DLauncher=$Launcher","/DPayload=$payload",
                 "/DOutput=$out","/DWork=$work")
    if ($Sandbox) { $options += '/DSandbox' }
    & $iscc /Q @options "$PSScriptRoot\windows.iss"
    if ($LASTEXITCODE) { throw 'Inno Setup failed.' }
    if (!$Sandbox) {
        & "$PSScriptRoot\feed.ps1" -Payload $payload -Output "$out\feed" -Edition $Edition -Version $Version -Signer $rsa
    }
    Write-Host "Windows $Edition $Version ready in $out"
} finally {
    $rsa.Dispose()
    $expected = [IO.Path]::GetFullPath($work)
    if ((Test-Path -LiteralPath $work) -and (Resolve-Path -LiteralPath $work).Path -eq $expected -and
        (Split-Path $expected) -eq [IO.Path]::GetFullPath($Build)) {
        Remove-Item -LiteralPath $expected -Recurse -Force
    }
}
