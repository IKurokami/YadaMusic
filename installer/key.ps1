param([switch]$Initialize)
$ErrorActionPreference = 'Stop'
$keyPath = Join-Path $env:LOCALAPPDATA 'YadaMusic-Signing\windows-v1.xml'
$publicPath = Join-Path $PSScriptRoot 'public.xml'
$rsa = New-Object System.Security.Cryptography.RSACryptoServiceProvider(3072, (New-Object System.Security.Cryptography.CspParameters(24)))
$rsa.PersistKeyInCsp = $false
if ($Initialize) {
    if ((Test-Path $keyPath) -or (Test-Path $publicPath)) { throw 'Signing identity already exists.' }
    $dir = [IO.Directory]::CreateDirectory((Split-Path $keyPath))
    $acl = New-Object Security.AccessControl.DirectorySecurity
    $acl.SetAccessRuleProtection($true, $false)
    $acl.AddAccessRule([Security.AccessControl.FileSystemAccessRule]::new(
        [Security.Principal.WindowsIdentity]::GetCurrent().User,'FullControl','ContainerInherit,ObjectInherit','None','Allow'))
    $dir.SetAccessControl($acl)
    [IO.File]::WriteAllText($keyPath, $rsa.ToXmlString($true))
    [IO.File]::WriteAllText($publicPath, $rsa.ToXmlString($false))
} else {
    $rsa.FromXmlString([IO.File]::ReadAllText($keyPath))
    if ($rsa.ToXmlString($false) -cne [IO.File]::ReadAllText($publicPath).Trim()) {
        throw 'Signing key does not match the pinned public key.'
    }
}
