# PicoScope-X Firmware

## Build (from `firmware/`)
```bash
export PICO_SDK_PATH=/path/to/pico-sdk
cmake -B build -DPICO_BOARD=pico2
cmake --build build -j4
firmware/
├── CMakeLists.txt
├── README.md
├── pico_sdk_import.cmake   # Official unmodified Pico SDK helper
└── src/
    ├── board_config.h
    ├── scope_types.h
    ├── tft_ili9341.h
    ├── tft_ili9341.cpp
    ├── capture.h
    ├── capture.cpp
    ├── trigger.h
    ├── trigger.cpp
    ├── power_ina219.h
    ├── power_ina219.cpp
    ├── ui_scope.h
    ├── ui_scope.cpp
    ├── serial_stream.h
    ├── serial_stream.cpp
    └── main.cpp
