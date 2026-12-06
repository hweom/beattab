# Noto Sans

FretMeNot uses Noto Sans Regular under the SIL Open Font License 1.1. See OFL.txt.
The source is the Noto project's hinted font, pinned to revision
`ffebf8c1ee449e544955a7e813c54f9b73848eac`:

https://github.com/notofonts/noto-fonts/blob/ffebf8c1ee449e544955a7e813c54f9b73848eac/hinted/ttf/NotoSans/NotoSans-Regular.ttf

Source SHA-256: `b85c38ecea8a7cfb39c24e395a4007474fa5a4fc864f6ee33309eb4948d232d5`.

The checked-in `src/font_data.inc` contains independently rasterized glyphs at
10, 20, 28 and 36 pixels. Each glyph is a packed 1-bit mask with proportional
advance and baseline bearings. There is no runtime TTF loader, floating-point
rasterizer, OS font dependency, or pixel enlargement. Rasterization uses FreeType monochrome hinting to preserve small strokes. Fonts remain monochrome, matching the panel framebuffer.

The repertoire is ASCII, Latin-1 printable characters, Cyrillic U+0400–045F and
punctuation U+2010–2026. Unsupported codepoints or malformed UTF-8 use `?`.
Complex shaping and arbitrary Unicode fonts are not implemented.

To regenerate (not needed for ordinary builds):

```sh
curl -L --fail https://raw.githubusercontent.com/notofonts/noto-fonts/ffebf8c1ee449e544955a7e813c54f9b73848eac/hinted/ttf/NotoSans/NotoSans-Regular.ttf -o assets/fonts/NotoSans-Regular.ttf
python3 -m venv build/font-venv
build/font-venv/bin/pip install Pillow==12.0.0
build/font-venv/bin/python tools/generate_font.py
```

The generator verifies the source checksum. The source TTF is an ignored local
regeneration input; the generated glyphs and license ship with the application.
Golden rendering tests detect changes to generated font output.
