param(
    [Parameter(Mandatory)][string]$Payload,
    [Parameter(Mandatory)][string]$Output,
    [Parameter(Mandatory)][ValidateSet('Full','Lite')][string]$Edition,
    [Parameter(Mandatory)][ValidatePattern('^\d+\.\d+\.\d+$')][string]$Version,
    [Parameter(Mandatory)][Security.Cryptography.RSACryptoServiceProvider]$Signer
)
$ErrorActionPreference = 'Stop'
$null = [IO.Directory]::CreateDirectory($Output)
$body = "YadaMusic-v1" + [char]9 + $Edition + [char]9 + $Version + [char]10
foreach ($file in (Get-ChildItem -LiteralPath $Payload -File -Recurse | Sort-Object FullName)) {
    $name = $file.FullName.Substring($Payload.Length+1).Replace('\','/')
    $sha = [Security.Cryptography.SHA256]::Create()
    $stream = $file.OpenRead()
    try { $hash = [BitConverter]::ToString($sha.ComputeHash($stream)).Replace('-','').ToLowerInvariant() }
    finally { $stream.Dispose(); $sha.Dispose() }
    $dest = Join-Path $Output "yada-$hash.gz"
    $tmp = "$dest.$([guid]::NewGuid()).tmp"
    try {
        $src = $file.OpenRead()
        try {
            $out = [IO.File]::Create($tmp)
            try {
                $gzip = [IO.Compression.GZipStream]::new($out,[IO.Compression.CompressionMode]::Compress)
                try { $src.CopyTo($gzip) } finally { $gzip.Dispose() }
            } finally { $out.Dispose() }
        } finally { $src.Dispose() }
        [IO.File]::Copy($tmp,$dest,$true)
    } finally { [IO.File]::Delete($tmp) }
    $body += "$hash" + [char]9 + $file.Length + [char]9 + $name + [char]10
}
$bytes = [Text.Encoding]::UTF8.GetBytes($body)
$sig = $Signer.SignData($bytes,[Security.Cryptography.CryptoConfig]::MapNameToOID('SHA256'))
$manifest = [Convert]::ToBase64String($sig) + [char]10 + $body
[IO.File]::WriteAllText((Join-Path $Output "YadaMusic-$Edition.manifest"),$manifest)
