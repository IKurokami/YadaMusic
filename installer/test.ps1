# Windows PowerShell 5.1. Uses a temporary signing identity, never the release key.
$ErrorActionPreference = 'Stop'
$work = Join-Path ([IO.Path]::GetTempPath()) "yada-update-$([guid]::NewGuid())"
$null = [IO.Directory]::CreateDirectory($work)
$pf = [Environment]::GetFolderPath('ProgramFilesX86')
$csc = & "$pf\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -find 'MSBuild\**\Bin\Roslyn\csc.exe' | Select-Object -First 1
$rsa = New-Object System.Security.Cryptography.RSACryptoServiceProvider(2048, (New-Object System.Security.Cryptography.CspParameters(24)))
$rsa.PersistKeyInCsp = $false
[IO.File]::WriteAllText("$work\public.xml",$rsa.ToXmlString($false))

function Exercise-Update([string]$edition) {
    $root = "$work\$edition"
    $base = "$root\versions\1.0.0"
    $next = "$root\versions\1.1.0"
    $payload = "$root\payload"
    $feed = "$root\fixture\download\v1.1.0"
    $latest = "$root\fixture\latest\download"
    $manifest = "$latest\YadaMusic-$edition.manifest"
    foreach ($dir in $base,$payload,$latest,$feed) { $null = [IO.Directory]::CreateDirectory($dir) }
    [IO.File]::WriteAllText("$root\active.txt",'1.0.0')
    [IO.File]::WriteAllText("$root\edition.txt",$edition)
    $exe = "$base\YadaUpdate.exe"
    $compilerArgs = @('/nologo','/target:exe','/platform:x64',"/define:TEST;$($edition.ToUpperInvariant())",
        "/resource:$work\public.xml,public.xml", "/out:$exe", '/reference:System.Windows.Forms.dll', "$PSScriptRoot\Update.cs")
    & $csc @compilerArgs
    if ($LASTEXITCODE) { throw 'Test compilation failed' }
    Copy-Item $exe $payload
    Copy-Item "$PSScriptRoot\YadaUpdate.exe.config" "$exe.config"
    Copy-Item "$exe.config" "$payload\YadaUpdate.exe.config"
    [IO.File]::WriteAllText("$base\YadaMusic.exe",'old')
    [IO.File]::WriteAllText("$base\obsolete.dll",'retired')
    [IO.File]::WriteAllText("$payload\YadaMusic.exe",'new')
    [IO.File]::WriteAllText("$payload\added.dll",'added')

    $stamp = "$root\checked"
    function Invoke-Check([int]$expected,[string]$version,[switch]$KeepTime,[switch]$Manual,[switch]$Startup) {
        if (!$KeepTime -and [IO.File]::Exists($stamp)) {
            [IO.File]::SetLastWriteTimeUtc($stamp,[DateTime]::UtcNow.AddHours(-6))
        }
        if ($Manual) { & $exe } elseif ($Startup) { & $exe --startup } else { & $exe --auto }
        if ($LASTEXITCODE -ne $expected -or [IO.File]::ReadAllText("$root\active.txt") -ne $version -or
            (Test-Path "$root\versions\.stage")) { throw "Unexpected update result for $edition" }
    }

    $other = if ($edition -eq 'Lite') { 'Full' } else { 'Lite' }
    & "$PSScriptRoot\feed.ps1" $payload $feed $other '1.1.0' $rsa
    [IO.File]::Copy("$feed\YadaMusic-$other.manifest",$manifest)
    Invoke-Check 1 '1.0.0'
    # The intentionally wrong feed fails whenever a worker actually fetches it.
    [IO.File]::SetLastWriteTimeUtc($stamp,[DateTime]::UtcNow.AddMinutes(-359))
    $prior = [IO.File]::GetLastWriteTimeUtc($stamp)
    Invoke-Check 0 '1.0.0' -KeepTime
    if ([IO.File]::GetLastWriteTimeUtc($stamp) -ne $prior) { throw 'Early check moved the deadline' }
    Invoke-Check 1 '1.0.0' -Startup -KeepTime
    if ([IO.File]::GetLastWriteTimeUtc($stamp) -le $prior) { throw 'Startup did not reset the deadline' }
    Invoke-Check 1 '1.0.0' -Startup -KeepTime
    Invoke-Check 0 '1.0.0' -KeepTime
    $prior = [IO.File]::GetLastWriteTimeUtc($stamp)
    Invoke-Check 1 '1.0.0' -Manual -KeepTime
    if ([IO.File]::GetLastWriteTimeUtc($stamp) -le $prior) { throw 'Manual check did not reset the deadline' }
    Invoke-Check 0 '1.0.0' -KeepTime
    [IO.File]::SetLastWriteTimeUtc($stamp,[DateTime]::UtcNow.AddHours(1))
    Invoke-Check 1 '1.0.0' -KeepTime
    & "$PSScriptRoot\feed.ps1" $payload $feed $edition '1.1.0' $rsa
    $good = [IO.File]::ReadAllText("$feed\YadaMusic-$edition.manifest")
    [IO.File]::WriteAllText($manifest,$good.Replace('1.1.0','1.2.0'))
    Invoke-Check 1 '1.0.0'
    [IO.File]::WriteAllText($manifest,$good)
    $same = ($good.Split([char]10) | Where-Object { $_.EndsWith('YadaUpdate.exe') }).Substring(0,64)
    [IO.File]::Delete("$feed\yada-$same.gz")
    $changed = ($good.Split([char]10) | Where-Object { $_.EndsWith('YadaMusic.exe') }).Substring(0,64)
    $blob = "$feed\yada-$changed.gz"
    $bytes = [IO.File]::ReadAllBytes($blob)
    [IO.File]::WriteAllBytes($blob, (New-Object byte[] 5))
    Invoke-Check 1 '1.0.0'
    # Valid compression and correct length, but the content has the wrong hash.
    $stream = [IO.File]::Create($blob)
    $gz = [IO.Compression.GZipStream]::new($stream,[IO.Compression.CompressionMode]::Compress)
    try { $gz.Write([Text.Encoding]::ASCII.GetBytes('bad'),0,3) }
    finally { $gz.Dispose(); $stream.Dispose() }
    Invoke-Check 1 '1.0.0'
    [IO.File]::WriteAllBytes($blob,$bytes)
    [IO.File]::WriteAllText("$root\updates.off",'')
    Invoke-Check 0 '1.0.0'
    $prior = [IO.File]::GetLastWriteTimeUtc($stamp)
    Invoke-Check 0 '1.0.0' -Startup -KeepTime
    if ([IO.File]::GetLastWriteTimeUtc($stamp) -ne $prior) { throw 'Disabled startup moved the deadline' }
    [IO.File]::Delete("$root\updates.off")
    [IO.File]::SetLastWriteTimeUtc($stamp,[DateTime]::UtcNow.AddMinutes(-1))
    Invoke-Check 0 '1.1.0' -Startup -KeepTime
    if ((Test-Path "$next\obsolete.dll") -or !(Test-Path "$next\added.dll") -or
        [IO.File]::ReadAllText("$next\YadaMusic.exe") -ne 'new' -or
        [IO.File]::ReadAllText("$base\YadaMusic.exe") -ne 'old' -or
        [IO.File]::ReadAllText("$root\previous.txt") -ne '1.0.0') { throw 'Bad version switch' }
    # A still-running player must not postpone the new version's next check.
    [IO.File]::SetLastWriteTimeUtc($stamp,[DateTime]::UtcNow.AddHours(-7))
    $prior = [IO.File]::GetLastWriteTimeUtc($stamp)
    Invoke-Check 0 '1.1.0' -KeepTime
    Invoke-Check 0 '1.1.0' -Startup -KeepTime
    if ([IO.File]::GetLastWriteTimeUtc($stamp) -ne $prior) { throw 'Stale player moved the deadline' }
    $exe = "$next\YadaUpdate.exe"
    Invoke-Check 0 '1.1.0'
    & "$PSScriptRoot\feed.ps1" $payload $latest $edition '1.0.0' $rsa
    Invoke-Check 0 '1.1.0'
    Write-Host "$edition update tests passed"
}

function Test-ReleaseSelection {
    $installer = "$work\installer"
    $dist = "$work\dist\windows\v1.2.0"
    $null = [IO.Directory]::CreateDirectory($installer)
    $null = [IO.Directory]::CreateDirectory($dist)
    Copy-Item "$PSScriptRoot\release-files.ps1","$work\public.xml" $installer
    foreach ($edition in 'Full','Lite') {
        [IO.File]::WriteAllText("$dist\YadaMusic-$edition-1.2.0-Setup.exe",'fixture')
        foreach ($version in '1.0.0','1.1.0','1.2.0') {
            $payload = "$work\$edition-$version"
            $output = if ($version -eq '1.2.0') { "$dist\feed" } else { "$installer\baselines\v$version" }
            $null = [IO.Directory]::CreateDirectory($payload)
            [IO.File]::WriteAllText("$payload\YadaMusic.exe","$edition-$version")
            [IO.File]::WriteAllText("$payload\YadaUpdate.exe",'unchanged')
            if ($version -ne '1.0.0') { [IO.File]::WriteAllText("$payload\new.dll",'shared') }
            if ($version -ne '1.1.0') { [IO.File]::WriteAllText("$payload\restored.dll",'restored') }
            & "$PSScriptRoot\feed.ps1" $payload $output $edition $version $rsa
        }
    }
    # Two installers, two manifests, two players, and both shared DLLs exactly once.
    $files = & "$installer\release-files.ps1" -Version '1.2.0' -ForGitHub
    if ($files.Count -ne 8 -or ($files -like '*YadaUpdate.exe*') -or
        !($files -like '*(new.dll)') -or !($files -like '*(restored.dll)')) { throw 'Bad skipped version coverage' }
    [IO.File]::AppendAllText("$installer\baselines\v1.0.0\YadaMusic-Full.manifest",'bad')
    try {
        & "$installer\release-files.ps1" -Version '1.2.0'
        throw 'Accepted a tampered baseline'
    } catch {
        if ($_.Exception.Message -notlike 'Bad signature:*') { throw }
    }
    Write-Host 'Release selection tests passed'
}

try {
    Test-ReleaseSelection
    Exercise-Update Full
    Exercise-Update Lite
} finally {
    $rsa.Dispose()
    $resolved = (Resolve-Path -LiteralPath $work).Path
    if ($resolved -eq $work -and (Split-Path $resolved -Leaf) -like 'yada-update-*') {
        Remove-Item -LiteralPath $resolved -Recurse -Force
    }
}
