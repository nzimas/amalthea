#!/usr/bin/env python3
"""src/font_outlines.hpp: Oxanium's outlines at weight 600, ASCII 32..126, 1000 units an em (macOS: CoreText reads the
variable font). smooth.cpp draws them at any size."""
import ctypes as C
from pathlib import Path

root = Path(__file__).resolve().parents[1]
cf = C.CDLL('/System/Library/Frameworks/CoreFoundation.framework/CoreFoundation')
cg = C.CDLL('/System/Library/Frameworks/CoreGraphics.framework/CoreGraphics')
ct = C.CDLL('/System/Library/Frameworks/CoreText.framework/CoreText')


def fn(lib, name, res, *args):
    f = getattr(lib, name)
    f.restype, f.argtypes = res, args
    return f


P, D, N = C.c_void_p, C.c_double, C.c_long


class Point(C.Structure):
    _fields_ = [('x', D), ('y', D)]


class Element(C.Structure):
    _fields_ = [('type', C.c_int32), ('points', C.POINTER(Point))]


number = fn(cf, 'CFNumberCreate', P, P, N, P)
make_dict = fn(cf, 'CFDictionaryCreateMutable', P, P, N, P, P)
put = fn(cf, 'CFDictionarySetValue', None, P, P, P)
keys = C.addressof(C.c_char.in_dll(cf, 'kCFTypeDictionaryKeyCallBacks'))
values = C.addressof(C.c_char.in_dll(cf, 'kCFTypeDictionaryValueCallBacks'))


def integer(v):
    return number(None, 9, C.byref(C.c_int(v)))


data = (root / 'assets/Oxanium.ttf').read_bytes()
provider = fn(cg, 'CGDataProviderCreateWithData', P, P, C.c_char_p, C.c_size_t, P)(None, data, len(data), None)
face = fn(cg, 'CGFontCreateWithDataProvider', P, P)(provider)
font = fn(ct, 'CTFontCreateWithGraphicsFont', P, P, D, P, P)(face, 1000, None, None)
axes, attributes = make_dict(None, 0, keys, values), make_dict(None, 0, keys, values)
put(axes, integer(0x77676874), integer(600))  # 'wght'
put(attributes, P.in_dll(ct, 'kCTFontVariationAttribute'), axes)
descriptor = fn(ct, 'CTFontDescriptorCreateWithAttributes', P, P)(attributes)
font = fn(ct, 'CTFontCreateCopyWithAttributes', P, P, D, P, P)(font, 1000, None, descriptor)
glyph_of = fn(ct, 'CTFontGetGlyphsForCharacters', C.c_bool, P, P, P, N)
advance_of = fn(ct, 'CTFontGetAdvancesForGlyphs', D, P, C.c_uint32, P, P, N)
path_of = fn(ct, 'CTFontCreatePathForGlyph', P, P, C.c_uint16, P)
Walk = C.CFUNCTYPE(None, P, C.POINTER(Element))
walk = fn(cg, 'CGPathApply', None, P, P, Walk)

outline, first, advance = [], [], []
for code in range(32, 127):
    ch, glyph = C.c_uint16(code), C.c_uint16()
    assert glyph_of(font, C.byref(ch), C.byref(glyph), 1), chr(code)
    first.append(len(outline))
    advance.append(round(advance_of(font, 0, C.byref(glyph), None, 1)))

    def take(_, element):
        e = element.contents
        assert e.type != 3, 'a cubic'
        outline.append(e.type)
        for i in range({0: 1, 1: 1, 2: 2, 4: 0}[e.type]):
            outline.extend((round(e.points[i].x), round(e.points[i].y)))

    path = path_of(font, glyph, None)
    if path:
        walk(path, None, Walk(take))
first.append(len(outline))


def rows(v):
    return ',\n'.join(','.join(map(str, v[i:i + 24])) for i in range(0, len(v), 24))


(root / 'src/font_outlines.hpp').write_text(f'''#pragma once
// Oxanium (assets/Oxanium-OFL.txt), weight 600, ASCII 32..126, 1000 units an em, y up (tools/make_outlines.py).
// Each outline: 0 x y begins a contour, 1 x y a line, 2 cx cy x y a quadratic curve, 4 closes it.
#include <cstdint>
namespace amalthea {{
static const int16_t fontOutline[] = {{
{rows(outline)}}};
static const int32_t fontOutlineFirst[96] = {{
{rows(first)}}};
static const int16_t fontAdvance[95] = {{
{rows(advance)}}};
}} // namespace amalthea
''')
print(len(outline), 'values;', 'GEN', sum(advance[ord(c) - 32] for c in 'GEN'))
