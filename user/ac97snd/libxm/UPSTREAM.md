# libxm

These sources come from libxm commit `f39f47cbd5738e996483a1dcb2283ac6f7038b7c`. The native build configures `xm.h` from `xm.h.in` and uses the settings in `ac97snd.c`. The upstream license is in `COPYING`. [Upstream commit](https://github.com/Artefact2/libxm/commit/f39f47cbd5738e996483a1dcb2283ac6f7038b7c)

The native build uses IEEE binary32 `float` and an include guard for the combined translation unit. The XM prescan checks that declared headers and sample data fit inside the file before allocating the decode context. The loader also supports the XMStrip pattern and sample headers and ModPlug four-bit ADPCM used by uFMOD.
