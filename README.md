# PicoScope-X
Picoscope-X is currently developing a hand-held oscilloscope based around the RP2350 (Raspberry Pi Pico 2) microcontroller. It includes both a 4-channel logic analyser and automatic range analogue front end, real-time rail voltage sensing and a 3.2” TFT screen for visualization. This features almost every feature od oscilloscope, great for beginner in electronics. Both PCB and software have been set-up to allow me to check (and re-check) the front end and SD recording functionality when I procure my test units. 

## HARDWARE FACILITIES

The system runs on a Raspberry PICO2 (RP2350), module that manages analog capture, 4-channel logic sampling, screen rendering, I2C power monitoring, multiplexer switching, and USB data streaming. Two BNC connectors inputs feed into a dual-channel analog front-end where resistor dividers scale signals to a safe 0–3.3V range, three BAT54S Schottky diodes protect against overvoltage and static, a CD74HC4053E multiplexer selects ranges, and an MCP6002 op-amp buffers and amplifies the signals. Alongside the analog inputs, a 5-pin header captures four digital logic channels and ground for timing analysis. For power management, an INA219 DC Current Measurement Module measures voltage, current, and power, while a 4.7-ohm power resistor stabilizes the rail, an IRLZ44N MOSFET switches the load, and dual headers with a blocking diode support internal 3.7V and external batteries. Finally, a 3.2-inch ILI9341 SPI touchscreen with a micro-SD card slot displays the interface, and two rotary switches let users change ranges, modes, and menus.

## SOFTWARE FACILITIES

The oscilloscope can read two analog channels, GPIO26 and GPIO27 and the user can choose a center value and AC coupling. The oscilloscope will then find the peak‑to‑peak voltage and the frequency of the analog channel by itself. To make sure the oscilloscope gets a signal, the oscilloscope uses both the main analog channel and four digital inputs, GPIO2 to GPIO5, for sampling that triggers on both rising and falling edges. The oscilloscope also uses noise‑reduction filters and a separate analog ground plane to keep the signal clear. The oscilloscope shows every analog waveform, every digital trace, trigger marks, grid lines and a real‑time status bar on a bright ILI9341 colour display that runs on a 40 MHz SPI bus. The oscilloscope keeps the power monitor, an I2C device at address 0x40, working in the background and does not slow down the display. The power monitor watches the input voltage, shunt voltage, current and power draw all the time. The oscilloscope lets the user change the coupling and trigger settings quickly with hardware buttons. The oscilloscope also lets the user send the summary numbers and the raw CSV waveform data to a PC using USB serial.


## Photos


EasyEDA Schematic
---
<img width="2250" height="1752" alt="Schematic_Picoscope_2026-12-27" src="https://github.com/user-attachments/assets/659928d3-2f97-4eda-b7ca-7dc86ac8dcf9" />

---
Routed PCB:

<img width="1072" height="580" alt="Screenshot 2026-12-26 144119" src="https://github.com/user-attachments/assets/66ea318e-bf4c-4757-a437-6ea2c40a619d" />

Front Side:
<img width="1262" height="660" alt="PCB_PCB_Picoscope_2_2026-12-27" src="https://github.com/user-attachments/assets/235f7815-dc46-455c-9657-96fe661e5ab7" />
Bottom Side:

<img width="1262" height="691" alt="PCB_PCB_Picoscope_2_2026-12-27 (1)" src="https://github.com/user-attachments/assets/d4c43e7e-c48a-422a-848f-206249be85ae" />

---
The 2d view:
    Toplayer:
    <img width="1492" height="747" alt="image" src="https://github.com/user-attachments/assets/60735816-fd98-4771-9f0b-408fba98c272" />
    Bottomlayer:
    <img width="1488" height="735" alt="image" src="https://github.com/user-attachments/assets/23e8ca5c-987d-4254-9830-6aabe21b3f7e" />

    
---
3D view-
    <img width="1476" height="805" alt="Screenshot 2026-12-27 180108" src="https://github.com/user-attachments/assets/c5170928-4ea9-4422-b3ac-8884c39f7e35" />


---

Bills Of Materials(BOM)

## Bill of Materials (BOM)

| Item | Qty | Supplier | Cost/Item | Total Cost | Link |
| :--- | :---: | :--- | :---: | :---: | :--- |
| Raspberry Pi Pico 2 (RP2350) | 1 | RoboticsBD | $13.22 | $13.22 | [RoboticsBD](https://store.roboticsbd.com/raspberry-pi/4358-raspberry-pi-pico-2-compatible-development-board-rp2350-microcontroller-usb-type-c-robotics-bangladesh.html) |
| 3.2 inch SPI TFT Display (ILI9341) | 1 | BDTronics | $11.86 | $11.86 | [BDTronics](https://www.bdtronics.com/3-2-inch-tft-spi-lcd-display-with-touch-panel-240-320-screen-ili9341-driver.html) |
| Rotary Encoder with Push Button | 2 | RoboticsBD | $1.40 | $2.80 | [RoboticsBD](https://store.roboticsbd.com/electronics-module/2041-360-degree-rotary-encoder-brick-sensor-module-robotics-bangladesh.html) |
| 3.7V 1200mAh Li-Po Battery with TP4056 | 1 | Hossain Electronics | $1.50 | $1.50 | Local (Rajshahi) |
| BNC Female Jack Panel Mount | 2 | RoboticsBD | $0.70 | $1.40 | [RoboticsBD](https://store.roboticsbd.com/connector/3606-bnc-to-screw-terminal-adapter-female-robotics-bangladesh.html) |
| Passive components | 1 | Hossain Electronics | $3.00 | $3.00 | Local (Rajshahi) |
| Custom PCB Fabrication | 1 | JLCPCB | $7.00 | $7.00 | [JLCPCB](https://jlcpcb.com) |
| MCP6002-E/P | 1 | BDTronics | $0.60 | $0.60 | [BDTronics](https://www.bdtronics.com/24lc256-e-p-eeprom-32kx8-2-5v-pdip-8.html) |
| CD74HC4053E | 1 | Hossain Electronics | $0.50 | $0.50 | Local (Rajshahi) |
| INA219BID | 1 | Hossain Electronics | $1.70 | $1.70 | Local (Rajshahi) |
| IRFZ44N MOSFET | 1 | RoboticsBD | $0.40 | $0.40 | [RoboticsBD](https://store.roboticsbd.com/analog-ics-/1277-irfz44n-mosfet-robotics-bangladesh.html) |
| Estimated total shipping | 1 | — | — | $2.00 | — |
| **Grand Total** | | | | **$45.98** | |

## Repository Structure
PicoScope-X
    ├── PCB/              # EasyEDA schematic files, PCB layout, and gerbers
    ├── firmware/         # source code for RP2350
    ├── docs/             # Datasheets, pinout diagrams, and testing logs
    └── README.md         # Project documentation
