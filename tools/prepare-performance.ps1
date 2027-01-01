# SPDX-License-Identifier: GPL-3.0-only
# Provision a local Full staging folder. No system Python changes.
[CmdletBinding()]
param([string]$Full = (Split-Path -Parent $PSScriptRoot), [switch]$VerifyOnly, [switch]$Resume)
$ErrorActionPreference = 'Stop'
$studio = Join-Path (Resolve-Path -LiteralPath $Full).Path 'studio'
if (!(Test-Path -LiteralPath (Join-Path $studio 'performance.py') -PathType Leaf)) {
    throw 'Point -Full at the folder containing YadaMusic.exe and studio in the Windows Full release.'
}
$engine = Join-Path $studio 'engine'
$python = Join-Path $engine 'Scripts\python.exe'
$cache = Join-Path $studio 'models\hub\checkpoints'
$weights = @{
    '04573f0d-f3cf25b2.th' = 'F3CF25B222C4EED7CD49DD8B2C9597D50C18BD154090F7B919CFA5F93CF22C49'
    '92cfc3b6-ef3bcb9c.th' = 'EF3BCB9C8B40D14AE5D51B6DB2587339CC12C6B77C0BE151CE6D69002E087BF2'
    '955717e8-8726e21a.th' = '8726E21A993978C7BA086D3872E7608D7D5BFCA646CA4ACA459FFDA844FAA8B4'
    'beat_this-final0.ckpt' = '8C328B45F59D8DD3DFF219253FF6A8D6482BE57D0133A29140E2FEBBF8EB8331'
    'd12395a8-e57c48e6.th' = 'E57C48E6B0E38AF4F7118D7BD08C49F0A0C0EDF7D09143BDD902EA0D237303E6'
    'f7e0c4bc-ba3fe64a.th' = 'BA3FE64AE8EF66AC9A4857222CE48EFBDC5EB3AD375CB79DD13DEBEE5AAA4066'
}
if (!$VerifyOnly) {
    if (!(Get-Command uv -CommandType Application -ErrorAction SilentlyContinue)) { throw 'Install uv first, then reopen PowerShell.' }
    if (Test-Path -LiteralPath $engine) {
        if (!$Resume -or !(Test-Path -LiteralPath $python -PathType Leaf)) {
            throw 'Use -Resume for an interrupted Studio setup or -VerifyOnly to check an existing installation.'
        }
    } else {
        uv venv --python 3.13 $engine
        if ($LASTEXITCODE) { throw 'Cannot create the Studio environment.' }
    }
    uv pip install --python $python --index-url https://download.pytorch.org/whl/cpu torch==2.8.0 torchaudio==2.8.0
    if ($LASTEXITCODE) { throw 'CPU PyTorch setup failed.' }
    uv pip install --python $python demucs==4.0.1 beat-this==1.1.0 numpy==2.6.0 soundfile==0.14.0 soxr==1.2.0 scipy==1.18.1 imageio-ffmpeg==0.8.2
    if ($LASTEXITCODE) { throw 'Studio dependencies failed.' }
    [void][IO.Directory]::CreateDirectory($cache)
} elseif (!(Test-Path -LiteralPath $python)) {
    $python = Join-Path $engine 'python.exe'
}
foreach ($file in $weights.Keys) {
    $path = Join-Path $cache $file
    if (!$VerifyOnly -and !(Test-Path -LiteralPath $path)) {
        $uri = if ($file.EndsWith('.th')) {
            "https://dl.fbaipublicfiles.com/demucs/hybrid_transformer/$file"
        } else {
            'https://cloud.cp.jku.at/public.php/dav/files/7ik4RrBKTS273gp/final0.ckpt'
        }
        $temp = "$path.$([guid]::NewGuid()).part"
        try {
            Invoke-WebRequest -Uri $uri -OutFile $temp -UseBasicParsing
            if ((Get-FileHash -LiteralPath $temp -Algorithm SHA256).Hash -ne $weights[$file]) { throw "Bad download $file" }
            Move-Item -LiteralPath $temp -Destination $path
        } finally {
            if (Test-Path -LiteralPath $temp -PathType Leaf) { Remove-Item -LiteralPath $temp -Force }
        }
    }
    if ((Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash -ne $weights[$file]) { throw "Bad model $file" }
}
$smoke = @"
import sys, os, pathlib, subprocess
os.environ["TORCH_HOME"] = str(pathlib.Path(sys.argv[1]) / "models")
import torch, torchaudio, soxr, scipy, soundfile, imageio_ffmpeg
from demucs.pretrained import get_model
from beat_this.inference import Audio2Beats
torch.set_num_threads(4)
for name in ("htdemucs", "htdemucs_ft"):
    assert set(get_model(name).sources) == {"vocals","bass","drums","other"}
Audio2Beats(device="cpu", dbn=False)
subprocess.run([imageio_ffmpeg.get_ffmpeg_exe(), "-version"], stdout=subprocess.DEVNULL, check=True)
print("Studio ready. Six verified checkpoints, both separators, beat detector and FFmpeg.")
"@
$smoke | & $python -I - $studio
if ($LASTEXITCODE) { throw 'Studio smoke test failed.' }
