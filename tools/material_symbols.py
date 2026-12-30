"""Rebuild the offline Material Symbols outline → fill resource using fontTools.

Run py tools/material_symbols.py at the repository root. Coordinates remain in
the original 960-unit em. Store both masters together so reversing a control
never switches glyphs, bounds, or contour order. No raster frames are needed.
"""
from pathlib import Path
from struct import pack
from fontTools.ttLib import TTFont
from fontTools.pens.basePen import BasePen

ROOT = Path(__file__).resolve().parents[1]


class Outline(BasePen):
    def __init__(self, glyphs):
        super().__init__(glyphs)
        self.commands = []

    def _moveTo(self, p):
        self.commands.append((1, p))

    def _lineTo(self, p):
        self.commands.append((2, p))

    def _qCurveToOne(self, p, q):
        self.commands.append((3, p, q))

    def _closePath(self):
        self.commands.append((4,))


def extract(font, code):
    glyphs = font.getGlyphSet()
    glyph = glyphs[font.getBestCmap()[code]]
    assert glyph.width == font['head'].unitsPerEm == 960
    pen = Outline(glyphs)
    glyph.draw(pen)
    return pen.commands


def build():
    fonts = [TTFont(ROOT / f'assets/Symbols{i}.ttf') for i in range(2)]
    codes = fonts[0].getBestCmap().keys()
    assert codes == fonts[1].getBestCmap().keys()
    offsets = [0] * 8192
    data = bytearray()
    for code in sorted(codes):
        assert 0xe000 <= code <= 0xffff
        start, end = (extract(font, code) for font in fonts)
        assert start and len(start) == len(end), hex(code)
        offsets[code - 0xe000] = len(offsets) * 2 + len(data) // 2
        data.extend(pack('<HH', len(start), int(start != end)))
        for a, b in zip(start, end):
            assert a[0] == b[0] and len(a) == len(b), hex(code)
            data.extend(pack('<H', a[0]))
            for (x, y), (u, v) in zip(a[1:], b[1:]):
                # Doubled units preserve implied TrueType curve midpoints.
                data.extend(pack('<4h', round(2*x-960), round(960-2*y),
                                 round(2*u-960), round(960-2*v)))
    return pack('<8192I', *offsets) + data


if __name__ == '__main__':
    result = build()
    (ROOT / 'assets/material-motion.bin').write_bytes(result)
    print(len(result), 'bytes')
