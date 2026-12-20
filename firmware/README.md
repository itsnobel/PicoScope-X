# PicoScope-X Firmware

## Build (from `firmware/`)
```bash
export PICO_SDK_PATH=/path/to/pico-sdk
cmake -B build -DPICO_BOARD=pico2
cmake --build build -j4
