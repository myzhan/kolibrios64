# h264bsd

The portable C decoder comes from [oneam/h264bsd at 42bcb5d](https://github.com/oneam/h264bsd/tree/42bcb5d753ad86d84903354bf3c68423c28adb7b). See [LICENSE.md](LICENSE.md) for the applicable licenses.

The Fplay port limits sequence parameter sets to Baseline and a coded frame of at most 2048 × 2048 pixels. Run `python3 tools/gen-fplay.py` from the repository root to regenerate the native x86-64 assembly.
