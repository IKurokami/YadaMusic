# Return exactly the two installers, manifests and blobs needed for one GitHub release.
param([Parameter(Mandatory)][ValidatePattern('^\d+\.\d+\.\d+$')][string]$Version)
$ErrorActionPreference = 'Stop'
$dir = Join-Path (Split-Path $PSScriptRoot) "dist\windows\v$Version"
$rsa = New-Object System.Security.Cryptography.RSACryptoServiceProvider(2048, (New-Object System.Security.Cryptography.CspParameters(24)))
$rsa.PersistKeyInCsp = $false
$rsa.FromXmlString([IO.File]::ReadAllText("$PSScriptRoot\public.xml"))
$files = @()
try {
    foreach ($edition in 'Full','Lite') {
        $files += (Get-Item -LiteralPath "$dir\YadaMusic-$edition-$Version-Setup.exe").FullName
        $manifest = "$dir\feed\YadaMusic-$edition.manifest"
        $data = [IO.File]::ReadAllText($manifest) -split [char]10, 2
        $sig = [Convert]::FromBase64String($data[0])
        $oid = [Security.Cryptography.CryptoConfig]::MapNameToOID('SHA256')
        if (!$rsa.VerifyData([Text.Encoding]::UTF8.GetBytes($data[1]),$oid,$sig)) { throw "Bad signature: $manifest" }
        $lines = $data[1].TrimEnd([char]10).Split([char]10)
        if ($lines[0] -cne ("YadaMusic-v1" + [char]9 + $edition + [char]9 + $Version)) { throw "Wrong manifest: $manifest" }
        $files += $manifest
        foreach ($line in ($lines | Select-Object -Skip 1)) {
            $hash,$length,$name = $line.Split([char]9)
            $blob = "$dir\feed\yada-$hash.gz"
            if ($blob -in $files) { continue }
            $sha = [Security.Cryptography.SHA256]::Create()
            $stream = [IO.File]::OpenRead($blob)
            try {
                $gz = [IO.Compression.GZipStream]::new($stream,[IO.Compression.CompressionMode]::Decompress)
                try { $actual = [BitConverter]::ToString($sha.ComputeHash($gz)).Replace('-','') }
                finally { $gz.Dispose() }
            } finally { $stream.Dispose(); $sha.Dispose() }
            if ($actual -ne $hash) { throw "Corrupt update payload: $name" }
            $files += $blob
        }
    }
    $files
} finally { $rsa.Dispose() }
