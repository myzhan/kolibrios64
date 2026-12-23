# Neural Network Perceptron

Native x86-64 port of Artem Yashin's KolibriOS NNP library and the May 2022 Points example. The module exports the original eight symbols from `/LIB/NNP.K64`. See `nnp.h` for the SysV AMD64 signatures. Keep the library open for the lifetime of a network, including its activation callbacks.

Launch `/PROGRAMS/NNP_POINTS.BIN` with an optional model path. The original five toolbar buttons work from left to right.

| Key | Action |
| --- | --- |
| N | Reset biases and weights |
| O | Open a model |
| S | Save the current model |
| R | Generate eight new training points |
| Space or Enter | Train for another 50,000 samples |
| Esc | Close |

The plot shows the two outputs of the 2–3–3–2 network as green and blue. The points have alternating target classes. Regenerating them keeps the current network. The original file format stores the network only, so points and cycle count are local to the running demo.

The loader accepts complete JSON objects and original NNP fragments with the fields in their original order. The writer produces complete JSON. Use `NNP_FF_JSON` even for a file named `.bin`. Upstream `nnp.asm` defines a binary format constant but only implements JSON. The port checks buffer lengths and layer sizes before changing the network.

Run `python3 -B user/nnp/generate.py` from the repository root to refresh both assembly includes. Add `--import-assets` to extract the original toolbar from the adjacent KolibriOS tree with Pillow. The checked-in includes assemble directly with fasm2. Run `python3 -B tests/stage2-desktop/check-nnp.py --bin-dir build/fasm2` to compare rendered pixels and saved parameters with an independent reference.
