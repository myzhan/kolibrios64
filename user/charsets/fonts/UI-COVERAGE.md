## Fixed cell coverage maps

`UI8.A4` is a raster conversion of [Droid Sans Mono](../../truetype/DroidSansMono.ttf) distributed with [its original license](../../truetype/Droid-LICENSE.txt).
`UI16.A4` is a modified, rasterized subset of [Noto Sans SC](https://github.com/google/fonts/tree/main/ofl/notosanssc), weight 450. Copyright 2014–2021 Adobe, distributed under [SIL OFL 1.1](SC-OFL.TXT). The input variable TTF has SHA-256 `a3041811a78c361b1de50f953c805e0244951c21c5bd412f7232ef0d899af0da`.

To regenerate, run `python3 tools/gen-ui-coverage.py 'NotoSansSC[wght].ttf'` with Pillow and fontTools. The images use the checked-in files directly. Each starts with `K4A1`. Row-major coverage occupies four bits per pixel, low nibble first. The 8×16 set covers ASCII 32 through 126. The 16×16 set indexes U+3000 through U+9FFF. Missing tiles contain only FF bytes and select the existing Unifont fallback.

The standard image ships both maps and the license in `/FONTS/UHD`. On first use of each cell width, applications check `/FONTS` first. If the map is absent and the logical desktop is at least 3840×2160, they also check the bundled directory. Smaller desktops retain their bitmap defaults. To enable coverage at any resolution, copy the maps and license into `/FONTS` and reopen the applications.
