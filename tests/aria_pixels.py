"""Compare decoded YadaMusic captures against a standalone upstream Aria render.
Usage: py tests/aria_pixels.py APP.EXE REFERENCE.EXE OUTPUT_DIR [--references-only]
The synthetic fixture needs no osu! installation, account or network access.
"""
import tempfile
import json
from pathlib import Path
import shutil
import subprocess
import sys
import wave
from PIL import Image, ImageChops

app, reference, out = [Path(p).resolve() for p in sys.argv[1:4]]
out.mkdir(exist_ok=True, parents=True)
fixture = out/'fixtures'
root = fixture/'Songs'/'test'
root.mkdir(exist_ok=True, parents=True)
chart = root/'circle.osu'
background = root/'bg.png'
shutil.copyfile(Path(__file__).resolve().parents[1]/'assets/YadaMusic.png', background)
with wave.open(str(root/'sample.wav'), 'wb') as audio:
    audio.setparams((1, 2, 44100, 0, 'NONE', ''))
    audio.writeframes(bytes(2*44100*24))
chart.write_text("""osu file format v14

[General]
AudioFilename: sample.wav
Mode: 0

[Metadata]
Title:Pulse timing fixture
Artist:Test
Creator:Test
Version:Flow

[Difficulty]
HPDrainRate:5
CircleSize:4
OverallDifficulty:5
ApproachRate:6
SliderMultiplier:1.4
SliderTickRate:1

[Events]
0,0,"bg.png",0,0

[TimingPoints]
0,500,4,2,0,80,1,0

[Colours]
Combo1 : 249,114,178
Combo2 : 89,195,255

[HitObjects]
100,124,2000,5,0,0:0:0:0:
240,144,2400,1,0,0:0:0:0:
380,226,2800,1,0,0:0:0:0:
280,170,4000,6,0,B|380:24|490:320,2,280
100,300,6150,1,0,0:0:0:0:
110,220,6500,1,0,0:0:0:0:
384,240,7400,6,0,P|288:92|120:210,1,360
256,192,10000,12,0,11300,0:0:0:0:
90,330,13500,5,0,0:0:0:0:
""", encoding='utf-8')
samples = [('approach',1810),('hit',2025),('snake',3100),('bezier',4625),
           ('repeat',5100),('tail',5810),('arc',7800),('spinner',10500)]
if '--references-only' not in sys.argv:
    profile = Path(tempfile.mkdtemp(dir=out))
    test = next(p/'plugin_market_test.exe' for p in [app.parent,app.parent.parent] if (p/'plugin_market_test.exe').exists())
    subprocess.run([test,profile,app.parent/'PluginStore','native-osu'], check=True)
report=[]
for name,ms in samples:
    w,h = (1280,720) if name in ('bezier','spinner') else (980,660)
    raw=out/(name+'.bgra')
    if '--use-references' not in sys.argv:
        subprocess.run([reference,chart,background,str(w),str(h),str(ms),raw],check=True,timeout=60)
    if '--references-only' in sys.argv:
        continue
    dest=out/(name+'.png')
    dest.unlink(missing_ok=True)
    subprocess.run([app,'--profile',profile,'--mute','--page','library',
                    '--osu-fixture',fixture,'--osu-song','1','--osu-difficulty','1',
                    '--at',str(ms/1000),'--snapshot',dest,'--size',f'{w}x{h}','--dpi','96'],
                    cwd=app.parent,timeout=35,check=True)
    expected=Image.frombytes('RGBA',(w,h),raw.read_bytes(),'raw','BGRA')
    actual=Image.open(dest).convert('RGBA')
    diff=ImageChops.difference(actual,expected)
    channels=diff.split()
    maximum=ImageChops.lighter(ImageChops.lighter(channels[0],channels[1]),channels[2])
    changed=w*h-maximum.histogram()[0]
    result=dict(scene=name,ms=ms,size=[w,h],pixels=w*h,different_rgb=changed,
                max_rgb_error=maximum.getextrema()[1],bounds=maximum.getbbox(),
                different_alpha=w*h-channels[3].histogram()[0])
    print(result,flush=True)
    report.append(result)
if report:
    (out/'report.json').write_text(json.dumps(report,indent=2))
    if any(row['different_rgb'] or row['different_alpha'] for row in report):
        sys.exit(1)
