#!/usr/bin/env python3
"""Expose SDL's Metal texture to the iPhone picture shader (borrowed pointer)."""
import pathlib
import sys

source = pathlib.Path(sys.argv[1]) / "src/render/metal/SDL_render_metal.m"
text = source.read_text()
anchor = "        texture->internal = (void *)CFBridgingRetain(texturedata);\n"
insert = (
    '        SDL_SetPointerProperty(SDL_GetTextureProperties(texture), "vf1.texture.metal",\n'
    '                               (__bridge void *)mtltexture);\n'
)
if text.count(anchor) != 1:
    raise SystemExit("SDL Metal CreateTexture changed; review the native colour bridge")
if (anchor + insert) not in text:
    source.write_text(text.replace(anchor, anchor + insert, 1))
