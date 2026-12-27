# Include a blob if any supported installation needs it, even when skipping versions.
param(
    [Parameter(Mandatory)][ValidatePattern('^\d+\.\d+\.\d+$')][string]$Version,
    [switch]$ForGitHub
)
$ErrorActionPreference = 'Stop'
$dir = Join-Path (Split-Path $PSScriptRoot) "dist\windows\v$Version"
$rsa = New-Object System.Security.Cryptography.RSACryptoServiceProvider(2048, (New-Object System.Security.Cryptography.CspParameters(24)))
$rsa.PersistKeyInCsp = $false
$rsa.FromXmlString([IO.File]::ReadAllText("$PSScriptRoot\public.xml"))
function Read-SignedFiles([string]$manifest,[string]$edition,[string]$expectedVersion) {
    $data = [IO.File]::ReadAllText($manifest) -split [char]10, 2
    $sig = [Convert]::FromBase64String($data[0])
    $oid = [Security.Cryptography.CryptoConfig]::MapNameToOID('SHA256')
    if (!$rsa.VerifyData([Text.Encoding]::UTF8.GetBytes($data[1]),$oid,$sig)) { throw "Bad signature: $manifest" }
    $lines = $data[1].TrimEnd([char]10).Split([char]10)
    if ($lines[0] -cne ("YadaMusic-v1" + [char]9 + $edition + [char]9 + $expectedVersion)) { throw "Wrong manifest: $manifest" }
    $entries = [ordered]@{}
    foreach ($line in ($lines | Select-Object -Skip 1)) {
        $hash,$length,$name = $line.Split([char]9)
        if ($hash -cnotmatch '^[a-f0-9]{64}$' -or $length -notmatch '^\d+$' -or !$name) { throw "Invalid entry: $manifest" }
        $entries.Add($name,$hash)
    }
    if (!$entries.Contains('YadaMusic.exe') -or !$entries.Contains('YadaUpdate.exe')) { throw "Incomplete manifest: $manifest" }
    return $entries
}

$files = @()
$labels = @{}
try {
    $baselines = Get-ChildItem -LiteralPath "$PSScriptRoot\baselines" -Directory -Filter 'v*' |
        Where-Object { [version]$_.Name.Substring(1) -lt [version]$Version }
    foreach ($edition in 'Full','Lite') {
        $setup = (Get-Item -LiteralPath "$dir\YadaMusic-$edition-$Version-Setup.exe").FullName
        $files += $setup
        $labels[$setup] = "$edition - Windows installer (.exe)"
        $manifest = "$dir\feed\YadaMusic-$edition.manifest"
        $current = Read-SignedFiles $manifest $edition $Version
        $previous = @(foreach ($base in $baselines) {
            Read-SignedFiles "$($base.FullName)\YadaMusic-$edition.manifest" $edition $base.Name.Substring(1)
        })
        $files += $manifest
        $labels[$manifest] = "Auto-update only - $edition manifest"
        foreach ($name in $current.Keys) {
            $hash = $current[$name]
            $needed = $previous.Count -eq 0
            foreach ($old in $previous) {
                if ($old[$name] -ne $hash) { $needed = $true; break }
            }
            if (!$needed) { continue }
            $blob = "$dir\feed\yada-$hash.gz"
            if ($blob -in $files) {
                $labels[$blob] = "Auto-update only - shared ($name)"
                continue
            }
            $sha = [Security.Cryptography.SHA256]::Create()
            $stream = [IO.File]::OpenRead($blob)
            try {
                $gz = [IO.Compression.GZipStream]::new($stream,[IO.Compression.CompressionMode]::Decompress)
                try { $actual = [BitConverter]::ToString($sha.ComputeHash($gz)).Replace('-','') }
                finally { $gz.Dispose() }
            } finally { $stream.Dispose(); $sha.Dispose() }
            if ($actual -ne $hash) { throw "Corrupt update payload: $name" }
            $files += $blob
            $labels[$blob] = "Auto-update only - $edition ($name)"
        }
    }
    foreach ($file in $files) {
        if ($ForGitHub) { "$file#$($labels[$file])" } else { $file }
    }
} finally { $rsa.Dispose() }
