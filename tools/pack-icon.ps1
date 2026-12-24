# Encode the original transparent app mark as a multi-resolution Windows icon.
# Run on Windows after replacing assets/YadaMusic.png.
using namespace System.Windows.Media
using namespace System.Windows.Media.Imaging
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName PresentationCore
$assets = (Resolve-Path (Join-Path $PSScriptRoot '../assets')).Path
$source = [BitmapFrame]::Create([uri](Join-Path $assets 'YadaMusic.png'))
if ($source.PixelWidth -ne $source.PixelHeight -or $source.PixelWidth -lt 256) {
    throw 'YadaMusic.png must be square and at least 256 pixels wide'
}
$pixels = [FormatConvertedBitmap]::new($source,[PixelFormats]::Pbgra32,$null,0)
$sizes = 16,20,24,28,32,36,40,44,48,56,60,64,72,80,96,128,192,256
$frames = [Collections.Generic.List[byte[]]]::new()
foreach($side in $sizes) {
    $ratio = $side / $source.PixelWidth
    $scaled = [TransformedBitmap]::new($pixels,[ScaleTransform]::new($ratio,$ratio))
    $png = [PngBitmapEncoder]::new()
    $png.Frames.Add([BitmapFrame]::Create($scaled))
    $stream = [IO.MemoryStream]::new()
    try {
        $png.Save($stream)
        $frames.Add($stream.ToArray())
    } finally { $stream.Dispose() }
}
$ico = [IO.MemoryStream]::new()
$writer = [IO.BinaryWriter]::new($ico)
try {
    $writer.Write([uint16]0)
    $writer.Write([uint16]1)
    $writer.Write([uint16]$sizes.Length)
    $offset = 6 + 16 * $frames.Count
    for($i=0; $i -lt $sizes.Length; $i++){
        $dimension = [byte]($sizes[$i] % 256)
        $writer.Write([byte[]]@($dimension,$dimension,0,0))
        $writer.Write([uint16]1)
        $writer.Write([uint16]32)
        $writer.Write([uint32]$frames[$i].Length)
        $writer.Write([uint32]$offset)
        $offset += $frames[$i].Length
    }
    foreach($frame in $frames){ $writer.Write($frame) }
    $writer.Flush()
    $ico.Position = 0
    $test = [IconBitmapDecoder]::new($ico,[BitmapCreateOptions]::PreservePixelFormat,[BitmapCacheOption]::OnLoad)
    if($test.Frames.Count -ne $sizes.Length){ throw 'Incomplete icon' }
    foreach($frame in $test.Frames){
        if($frame.PixelWidth -notin $sizes -or $frame.PixelHeight -ne $frame.PixelWidth){throw 'Incorrect icon size'}
    }
    [IO.File]::WriteAllBytes((Join-Path $assets 'YadaMusic.ico'),$ico.ToArray())
    Write-Output "Packed $($source.PixelWidth)px PNG into $($frames.Count) icon sizes."
} finally { $writer.Dispose(); $ico.Dispose() }
