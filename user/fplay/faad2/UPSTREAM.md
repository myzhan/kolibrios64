# FAAD2

Code from FAAD2 is copyright (c) Nero AG, www.nero.com

The AAC decoder comes from [knik0/faad2 at a335040](https://github.com/knik0/faad2/tree/a335040022e14ff9b6c54bbd459590d4c7edffe8). The Fplay build uses the fixed-point AAC-LC, SBR and parametric stereo decoders under [the GPL](COPYING). Regenerate the native x86-64 assembly with `python3 tools/gen-fplay.py`.

The native build retains 960-sample windows, reports the core rate when implicit upsampling is disabled, and clamps malformed parametric stereo values without writing to host stdio.

The decoder initialization reports eight channels for AAC channel configuration 7, matching its decoded frame layout.
PCE channel positions follow the order of the decoded elements, including the 5.1 side-element representation produced by FFmpeg.
