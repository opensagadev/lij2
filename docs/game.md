# What is particular about LIJ2

## Ogg and Vorbis

The game links libogg 1.1.3 and libvorbis 1.2.0 statically, so their code is part of what LIJ2 has to match. The exe names the
version itself: `Xiph.Org libVorbis I 20070622` is 1.2.0. [Setup](https://github.com/opensagadev/decomp-tools/blob/main/docs/setup.md#third-party-code) says where the sources come from. The
libvorbis core and libogg use the game's flags; `vorbisfile.c` is compiled with `/GS` (`EXCEPTIONS` in `tools/settings.py`). The
licenses are in each folder's `COPYING` in `src/lib/`.
