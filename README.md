# PicoScope-X
Picoscope-X is currently developing a hand-held oscilloscope based around the RP2350 (Raspberry Pi Pico 2) microcontroller. It includes both a 4-channel logic analyser and automatic range analogue front end, real-time rail voltage sensing and a 3.2” TFT screen. This features almost every feature od oscilloscope, great for beginner in electronics. Both PCB and software have been set-up to allow me to check (and re-check) the front end and SD recording functionality when I procure my test units. 

## HARDWARE FACILITIES

The system runs on a Raspberry PICO2 (RP2350), module that manages analog capture, 4-channel logic sampling, screen rendering, I2C power monitoring, multiplexer switching, and USB data streaming. Two BNC probe inputs feed into a dual-channel analog front-end where resistor dividers scale signals to a safe 0–3.3V range, three BAT54S Schottky diodes protect against overvoltage and static, a CD74HC4053E multiplexer selects ranges, and an MCP6002 op-amp buffers and amplifies the signals. Alongside the analog inputs, a 5-pin header captures four digital logic channels and ground for timing analysis. For power management, an INA219 sensor with a 0.1-ohm shunt resistor measures voltage, current, and power, while a 4.7-ohm power resistor stabilizes the rail, an IRLZ44N MOSFET switches the load, and dual headers with a blocking diode support internal 3.7V and external batteries. Finally, a 3.2-inch ILI9341 SPI touchscreen with a micro-SD card slot displays the interface, and two rotary switches let users change ranges, modes, and menus.

## SOFTWARE FACILITIES

Two analogue (GPIO26 and GPIO27) inputs are analysed through centre and AC coupling to determine both the p-p values and the frequency of the first input signal. Both the first analogue, and the 4 digital (GPIO2-5) channels support both positive and negative going signal edge triggered sampling and have anti-noise functionality. The analogues and digital samples are then graphed under the analogues. Using an ILI9341 colour display and a 40MHz SPI interface, graphs of the grid, axes, analogues and trigger information together with digital channels, and status bars are produced. Concurrently, a 0x40 I2C sensor continuously acquires information regarding the voltage in, shunt voltage, current and power. This is done in such a way that does not affect the graph updating speed. Lastly, hardware buttons are analysed so that coupling and triggering can be altered. Summary and optionally CSV formatted data is then transferred via a USB serial link to a computer.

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

## Repository Structure
PicoScope-X
├── PCB/              # EasyEDA schematic files, PCB layout, and gerbers
├── firmware/         # source code for RP2350
├── docs/             # Datasheets, pinout diagrams, and testing logs
└── README.md         # Project documentation
