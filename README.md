# PicoScope-X
Picoscope-X is currently developing a hand-held oscilloscope based around the RP2350 (Raspberry Pi Pico 2) microcontroller. It includes both a 4-channel logic analyser and automatic range analogue front end, real-time rail voltage sensing and a 3.2” TFT screen for visualization. This features almost every feature od oscilloscope, great for beginner in electronics. Both PCB and software have been set-up to allow me to check (and re-check) the front end and SD recording functionality when I procure my test units. 

## HARDWARE FACILITIES

The system runs on a Raspberry PICO2 (RP2350), module that manages analog capture, 4-channel logic sampling, screen rendering, I2C power monitoring, multiplexer switching, and USB data streaming. Two BNC connectors inputs feed into a dual-channel analog front-end where resistor dividers scale signals to a safe 0–3.3V range, three BAT54S Schottky diodes protect against overvoltage and static, a CD74HC4053E multiplexer selects ranges, and an MCP6002 op-amp buffers and amplifies the signals. Alongside the analog inputs, a 5-pin header captures four digital logic channels and ground for timing analysis. For power management, an INA219 sensor with a 0.1-ohm shunt resistor measures voltage, current, and power, while a 4.7-ohm power resistor stabilizes the rail, an IRLZ44N MOSFET switches the load, and dual headers with a blocking diode support internal 3.7V and external batteries. Finally, a 3.2-inch ILI9341 SPI touchscreen with a micro-SD card slot displays the interface, and two rotary switches let users change ranges, modes, and menus.

## SOFTWARE FACILITIES

Two analogue (GPIO26 and GPIO27) inputs are analysed through centre and AC coupling to determine both the p-p values and the frequency of the first input signal. Both the first analogue, and the 4 digital (GPIO2-5) channels support both positive and negative going signal edge triggered sampling and have anti-noise functionality(The ground for signal(AGND) is separated from the real one to reduct noise). The analogues and digital samples are then graphed under the analogues. Using an ILI9341 colour display and a 40MHz SPI interface, graphs of the grid, axes, analogues and trigger information together with digital channels, and status bars are produced. Concurrently, a 0x40 I2C sensor continuously acquires information regarding the voltage in, shunt voltage, current and power. This is done in such a way that does not affect the graph updating speed. Lastly, hardware buttons are analysed so that coupling and triggering can be altered. Summary and optionally CSV formatted data is then transferred via a USB serial link to a computer.

## Photos


EasyEDA Schematic
---
<img width="2250" height="1756" alt="Schematic_Picoscope_2026-12-20" src="https://github.com/user-attachments/assets/151a901a-b9bd-42f7-997e-c83f7bcc00b8" />
---
The PCB designs are kinda cool. Looks like professional design.
---
<img width="1082" height="584" alt="Screenshot 2026-12-20 002654" src="https://github.com/user-attachments/assets/057ced1a-8cc7-4966-a612-92de50177682" />
<img width="1136" height="759" alt="Screenshot 2026-12-20 003653" src="https://github.com/user-attachments/assets/70d3c7de-9a2c-4186-909d-4b8c53c781f2" />
<img width="1097" height="665" alt="Screenshot 2026-12-20 003702" src="https://github.com/user-attachments/assets/98d77f73-97b9-4a68-bc8c-f1b51ffbe825" />
---
The 2d view-
    Toplayer
    <img width="1141" height="638" alt="Screenshot 2026-12-20 004449" src="https://github.com/user-attachments/assets/c5a310ac-0c24-4366-b2de-a498476b6a01" />
    Bottomlayer
    <img width="1160" height="647" alt="Screenshot 2026-12-20 004501" src="https://github.com/user-attachments/assets/8810482c-693a-49db-8bc2-f0877482d2f6" />
---
3D view-
    <img width="1155" height="572" alt="Screenshot 2026-12-20 004540" src="https://github.com/user-attachments/assets/5479db6a-a952-4cb7-9b58-c311c7f2d2a0" />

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
