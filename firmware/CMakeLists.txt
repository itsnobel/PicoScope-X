cmake_minimum_required(VERSION 3.13)

if(NOT DEFINED PICO_BOARD)
    set(PICO_BOARD pico2 CACHE STRING "Board type")
endif()

include(pico_sdk_import.cmake)

project(picoscope_x C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

pico_sdk_initialize()

set(FIRMWARE_SOURCES "")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")
    list(APPEND FIRMWARE_SOURCES src/main.cpp)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/capture.cpp")
    list(APPEND FIRMWARE_SOURCES src/capture.cpp)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/trigger.cpp")
    list(APPEND FIRMWARE_SOURCES src/trigger.cpp)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/power_ina219.cpp")
    list(APPEND FIRMWARE_SOURCES src/power_ina219.cpp)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/tft_ili9341.cpp")
    list(APPEND FIRMWARE_SOURCES src/tft_ili9341.cpp)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/ui_scope.cpp")
    list(APPEND FIRMWARE_SOURCES src/ui_scope.cpp)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/serial_stream.cpp")
    list(APPEND FIRMWARE_SOURCES src/serial_stream.cpp)
endif()

if(FIRMWARE_SOURCES)
    add_executable(picoscope_x ${FIRMWARE_SOURCES})
    target_include_directories(picoscope_x PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
    )
    target_compile_options(picoscope_x PRIVATE
        -Wall
        -Wextra
        -Wno-unused-parameter
    )
    target_link_libraries(picoscope_x
        pico_stdlib
        hardware_adc
        hardware_spi
        hardware_dma
        hardware_pio
        hardware_i2c
    )
    pico_enable_stdio_usb(picoscope_x 1)
    pico_enable_stdio_uart(picoscope_x 0)
    pico_add_extra_outputs(picoscope_x)
else()
    add_custom_target(picoscope_x_skeleton ALL
        COMMAND ${CMAKE_COMMAND} -E echo "PicoScope-X Step 1 skeleton configured (no src/*.cpp yet)"
    )
endif()
