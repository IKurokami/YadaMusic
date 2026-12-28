# SPDX-License-Identifier: GPL-3.0-only
# Inspect --snapshot output without capturing the desktop or reading a user profile.
param([Parameter(Mandatory=$true)][string]$Directory)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
function Read-PanelBitmap([string]$fileName) {
    return [Drawing.Bitmap]::new((Resolve-Path -LiteralPath (Join-Path $Directory $fileName)).Path)
}
function Get-EdgeAlpha($image,[string]$side,[int]$distance) {
    switch ($side) {
        'top'    { return $image.GetPixel(240,$distance).A }
        'bottom' { return $image.GetPixel(240,$image.Height-1-$distance).A }
        'left'   { return $image.GetPixel($distance,300).A }
        'right'  { return $image.GetPixel($image.Width-1-$distance,300).A }
    }
}
foreach($side in 'top','bottom','left','right'){
    $status=Get-Content -LiteralPath (Join-Path $Directory "$side-backdrop.txt")
    if($status -ne '0'){throw "The desktop backdrop for $side was unavailable ($status)"}
    foreach($state in '','-opening','-queue'){
        $image=Read-PanelBitmap "$side$state.png"
        try {
            $previous=0
            for($i=0;$i -le 24;$i++){
                $alpha=Get-EdgeAlpha $image $side $i
                if(($alpha+3) -lt $previous -or ($i -eq 0 -and $alpha -gt 2)){throw "Invalid fade at $side$state pixel $i"}
                $previous=$alpha
            }
            if((Get-EdgeAlpha $image $side 80) -lt 110){throw "Missing interior in $side$state"}
            if($state -eq '-opening'){
                $extent=if($side -in 'top','bottom'){$image.Height}else{$image.Width}
                if((Get-EdgeAlpha $image $side ([int]($extent*.75))) -ne 0){throw "Exposed pixels ahead of $side reveal"}
            }
        }finally{$image.Dispose()}
    }
}
$reference=Read-PanelBitmap 'reference.png'
$panel=Read-PanelBitmap 'bottom.png'
try {
    if($reference.Width -ne 1295 -or $reference.Height -ne 814){throw 'Reference viewport must be 1295x814 at 96 DPI'}
    # The glass intentionally differs from the opaque main player. Compare
    # the three transport keys, whose palette and positions are still shared.
    $delta=0L
    $samples=0
    foreach($x in 60,100,160,225,275,310){
        for($y=530;$y -lt 550;$y+=2){
            $a=$reference.GetPixel(893+$x,76+$y)
            $b=$panel.GetPixel($x,$y)
            $delta += [Math]::Abs($a.R-$b.R)+[Math]::Abs($a.G-$b.G)+[Math]::Abs($a.B-$b.B)
            $samples++
        }
    }
    if($delta/(3*$samples) -gt 4){throw 'Transport palette or geometry changed'}
    $opacity=$panel.GetPixel(12,430).A
    if($opacity -lt 110 -or $opacity -gt 210){throw "Unexpected glass alpha: $opacity"}
    "Verified desktop composition, hover + queue clicks, four edge reveals, glass alpha $opacity and transport palette"
}finally{$reference.Dispose();$panel.Dispose()}

$motion=Join-Path $Directory 'motion'
if(Test-Path -LiteralPath $motion){
    $geometry=Get-Content -LiteralPath (Join-Path $motion 'geometry.txt')
    if($geometry.Count -ne 116){throw 'Incomplete animation'}
    $previous=0.0
    $opening=$false
    $closing=$false
    $departed=@($false,$false,$false,$false,$false)
    $returned=@($false,$false,$false,$false,$false)
    $rest=$geometry[0] -split ' '
    for($i=0;$i -lt $geometry.Count;$i++){
        $item=$geometry[$i] -split ' '
        $p=[double]$item[0]
        if($p -lt 0 -or $p -gt 1 -or ($i -lt 78 -and $p -lt $previous) -or ($i -ge 78 -and $p -gt $previous)){
            throw "Inconsistent compact player animation at frame $i"
        }
        if($p -gt 0 -and $p -lt 1){
            if($i -lt 78){$opening=$true}else{$closing=$true}
        }
        if($p -eq 1 -and [float]$item[3] -ne 0){throw 'Duplicate album art while expanded'}
        if($item.Count -ne 24){throw "Missing compact element bounds at frame $i"}
        for($k=0;$k -lt 5;$k++){
            $j=4+4*$k
            $w=[double]$item[$j+2]
            if($p -ge .9995 -and $w -ne 0){throw "Element $k remained in the expanded slot at frame $i"}
            if($w -gt 0 -and [double]$item[$j+1] -lt ([double]$rest[$j+1]-.5)){
                if($i -lt 78){$departed[$k]=$true}else{$returned[$k]=$true}
            }
        }
        $previous=$p
        $file=Join-Path $motion ('{0:000}.png' -f $i)
        if(!(Test-Path -LiteralPath $file)){throw "Missing frame $i"}
    }
    if(!$opening -or !$closing -or $geometry[0] -ne $geometry[-1]){throw 'The sleeve did not return to its original slot'}
    if($departed -contains $false -or $returned -contains $false){throw 'A label or transport control did not travel in both directions'}
    'Verified 116 frames, including artwork, both labels and all three transport controls'
}
