# PicoScope Schematic Pinout & Net Connections

Reference document generated from `SCH_New.json` (**Sheet_1**, Rev `1.0`).

> **Note:** Resistor values reflect the custom labels set in the schematic (e.g., `R1` is `4.7r 5W`, `R2` is `0.1Ω 1W`). All standard through-hole resistors share the `RES-TH_BD2.3-L6.5-P10.50-D0.5` footprint.

---

## 1. U1 — COLOREASYPICO2-RP2350 (Main Controller)

| Pin | Label | Connected To / Net |
| :--- | :--- | :--- |
| 1 | `G00` | `R4` (100Ω) Pin 1 → `U2` Pin 15 (`T_CS`) |
| 2 | `G01` | `R6` (10kΩ) Pin 2 → `H3` Pin 1 (`TEST+`) & `R8` (470Ω) Pin 1 |
| 3 | `GND` | `GND` |
| 4 | `G02` | `R9` (1kΩ) Pin 2 → `H4` Pin 3 (`Logic Ch2`) |
| 5 | `G03` | `U3` Pin 11 (`S0`) |
| 6 | `G04` | `R10` (1kΩ) Pin 2 → `H4` Pin 4 (`Logic Ch3`), `U3` Pin 10 (`S1`) |
| 7 | `G05` | `R10` (1kΩ) Pin 2 → `H4` Pin 4 (`Logic Ch3`) |
| 8 | `GND` | `GND` |
| 9 | `G06` | `SW1` Pin 1 (`A`) |
| 10 | `G07` | `SW1` Pin 3 (`B`), `C2` (100nF) Pin 1 |
| 11 | `G08` | `SW1` Pin 5 (`SW`) |
| 12 | `G09` | `U2` Pin 1 (`SD_CS`) |
| 13 | `GND` | `GND` |
| 14 | `G10` | `U2` Pin 7 (`CS`) |
| 15 | `G11` | `SW2` Pin 5 (`SW`) |
| 16 | `G12` | `R17` (100Ω) Pin 2 → `Q2` Gate, `R18` (4.7kΩ) Pin 2 |
| 17 | `G13` | `R19` (1kΩ) Pin 1 → `Q1` Base, `R20` (4.7kΩ) Pin 2 |
| 18 | `GND` | `GND` |
| 19 | `G14` | `U8` Pin 3 (`SDA`), `R21` (4.7kΩ) Pin 2 |
| 20 | `G15` | `U8` Pin 4 (`SCL`), `R22` (4.7kΩ) Pin 2 |
| 21 | `G16` | `U2` Pin 13 (`MISO`) |
| 22 | `G17` | `U2` Pin 7 (`CS`) |
| 23 | `GND` | `GND` |
| 24 | `G18` | `U2` Pin 4 (`SD_SCK`), `U2` Pin 11 (`SCK`), `U2` Pin 14 (`T_CLK`) |
| 25 | `G19` | `U2` Pin 2 (`SD_MOSI`), `U2` Pin 10 (`MOSI`), `U2` Pin 16 (`T_DIN`) |
| 26 | `G20` | `U2` Pin 8 (`RST`) |
| 27 | `G21` | `U2` Pin 9 (`D/C`) |
| 28 | `GND` | `GND` |
| 29 | `G22` | `U2` Pin 1 (`SD_CS`) |
| 30 | `RUN` | NC (No Connect) |
| 31 | `G26` | `R25` (100Ω) Pin 2 → `U4.1` Pin 1 (`VOUTA`) |
| 32 | `G27` | `R26` (100Ω) Pin 2 → `U4.2` Pin 7 (`VOUTB`) |
| 33 | `GND` | `GND` |
| 34 | `G28` | `R27` (1kΩ) Pin 2 → `U7` Pin 3 (`K` / Common) |
| 35 | `VREF` | `C7` (100nF) Pin 1, `C9` (10uF) Pin 1 |
| 36 | `3V3` | `VCC` |
| 37 | `3V3_EN` | NC (No Connect) |
| 38 | `GND` | `GND` |
| 39 | `VSYS` | `D2` (1N4148TR) Cathode (`C`) |
| 40 | `VBUS` | NC (No Connect) |

---

## 2. U2 — ILI9341 LCD TFT (3.2" Display + Touch + SD)

| Pin | Label | Connected To / Net |
| :--- | :--- | :--- |
| 1 | `SD_CS` | `U1` Pin 29 (`G22`) |
| 2 | `SD_MOSI` | `U1` Pin 25 (`G19`) |
| 3 | `SD_MISO` | `U2` Pin 17 (`T_DO`) |
| 4 | `SD_SCK` | `U1` Pin 24 (`G18`) |
| 5 | `VCC` | `VCC` |
| 6 | `GND` | `GND` |
| 7 | `CS` | `U1` Pin 22 (`G17`) |
| 8 | `RST` | `U1` Pin 26 (`G20`) |
| 9 | `D/C` | `U1` Pin 27 (`G21`) |
| 10 | `MOSI` | `U1` Pin 25 (`G19`) |
| 11 | `SCK` | `U1` Pin 24 (`G18`) |
| 12 | `LED` | `VCC` |
| 13 | `MISO` | `U1` Pin 21 (`G16`) |
| 14 | `T_CLK` | `U1` Pin 24 (`G18`) |
| 15 | `T_CS` | `R4` (100Ω) Pin 1 → `U1` Pin 1 (`G00`) |
| 16 | `T_DIN` | `U1` Pin 25 (`G19`) |
| 17 | `T_DO` | `U2` Pin 3 (`SD_MISO`) |
| 18 | `T_IRQ` | NC (No Connect) |

---

## 3. U3 — CD74HC4053E (Analog Multiplexer)

| Pin | Label | Connected To / Net |
| :--- | :--- | :--- |
| 1 | `B1` | NC (No Connect) |
| 2 | `B0` | `R32` (24.9kΩ) Pin 1 → `GND` |
| 3 | `C1` | NC (No Connect) |
| 4 | `CN` | NC (No Connect) |
| 5 | `C0` | NC (No Connect) |
| 6 | `E#` | `GND` |
| 7 | `VEE` | `GND` |
| 8 | `GND` | `GND` |
| 9 | `S2` | `GND` |
| 10 | `S1` | `U1` Pin 6 (`G04`) |
| 11 | `S0` | `U1` Pin 5 (`G03`) |
| 12 | `A0` | `R33` (24.9kΩ) Pin 1 → `GND` |
| 13 | `A1` | NC (No Connect) |
| 14 | `AN` | `U4.1` Pin 3 (`VINA+`), `R28` (100kΩ) Pin 1, `R30` (20kΩ) Pin 2 |
| 15 | `BN` | `U4.2` Pin 5 (`VINB+`), `R29` (100kΩ) Pin 1, `R31` (20kΩ) Pin 2 |
| 16 | `VCC` | `VCC`, `C10` (100nF) Pin 2 |

---

## 4. U4 — MCP6002-E/P (Dual Op-Amp)

| Pin | Subpart / Label | Connected To / Net |
| :--- | :--- | :--- |
| 1 | `U4.1` `VOUTA` | `R25` (100Ω) Pin 1 → `U1` Pin 31 (`G26`), `U4.1` Pin 2 (`VINA-`) |
| 2 | `U4.1` `VINA-` | `U4.1` Pin 1 (`VOUTA`) (Unity Gain Buffer) |
| 3 | `U4.1` `VINA+` | `U3` Pin 14 (`AN`), `U6` Pin 3 (`K` / Common), `R28` (100kΩ) Pin 1 |
| 4 | `VSS` | `GND` |
| 5 | `U4.2` `VINB+` | `U3` Pin 15 (`BN`), `U5` Pin 3 (`K` / Common), `R29` (100kΩ) Pin 1 |
| 6 | `U4.2` `VINB-` | `U4.2` Pin 7 (`VOUTB`) (Unity Gain Buffer) |
| 7 | `U4.2` `VOUTB` | `R26` (100Ω) Pin 1 → `U1` Pin 32 (`G27`), `U4.2` Pin 6 (`VINB-`) |
| 8 | `VDD` | `VCC` |

---

## 5. U8 — INA219BID (Current / Power Sensor)

| Pin | Label | Connected To / Net |
| :--- | :--- | :--- |
| 1 | `A1` | `GND` |
| 2 | `A0` | `GND` |
| 3 | `SDA` | `U1` Pin 19 (`G14`), `R21` (4.7kΩ) Pin 2 |
| 4 | `SCL` | `U1` Pin 20 (`G15`), `R22` (4.7kΩ) Pin 2 |
| 5 | `VS` | `VCC`, `C11` (100nF) Pin 2 |
| 6 | `GND` | `GND`, `C11` (100nF) Pin 1 |
| 7 | `IN–` | `R2` (0.1Ω 1W) Pin 2, `R1` (4.7Ω 5W) Pin 1 |
| 8 | `IN+` | `H2` Pin 1 (`Ext. Battery +`), `R2` (0.1Ω 1W) Pin 1 |

---

## 6. Clamping Diodes (BAT54S — U5, U6, U7)

| Ref | Pin 1 (`A1`) | Pin 2 (`A2`) | Pin 3 (`K` / Common) |
| :--- | :--- | :--- | :--- |
| **U5** | `GND` | `VCC` | `U4.2` Pin 5 (`VINB+`) |
| **U6** | `GND` | `VCC` | `U4.1` Pin 3 (`VINA+`) |
| **U7** | `GND` | `VCC` | `R27` (1kΩ) Pin 2 → `U1` Pin 34 (`G28`) |

---

## 7. Transistors & Buzzer (Q1, Q2, BUZZER, D1, D2)

| Ref | Part | Pin | Name | Connected To / Net |
| :--- | :--- | :--- | :--- | :--- |
| **Q1** | `S8050` | 1 | `B` (Base) | `R19` (1kΩ) Pin 2 |
| **Q1** | `S8050` | 2 | `E` (Emitter) | `GND` |
| **Q1** | `S8050` | 3 | `C` (Collector) | `BUZZER` Pin 2 (`-`), `D1` Anode (`A`) |
| **BUZZER** | `BUZZER-12X9` | 1 | `+` | `VCC`, `D1` Cathode (`C`) |
| **BUZZER** | `BUZZER-12X9` | 2 | `-` | `Q1` Collector (`C`), `D1` Anode (`A`) |
| **D1** | `1N4148TR` | 1 | `C` (Cathode) | `VCC`, `BUZZER` Pin 1 (`+`) |
| **D1** | `1N4148TR` | 2 | `A` (Anode) | `Q1` Collector (`C`), `BUZZER` Pin 2 (`-`) |
| **D2** | `1N4148TR` | 1 | `C` (Cathode) | `U1` Pin 39 (`VSYS`) |
| **D2** | `1N4148TR` | 2 | `A` (Anode) | `H1` Pin 2 (`3.7v+`) |
| **Q2** | `IRLZ44N` | 1 | `G` (Gate) | `R17` (100Ω) Pin 1, `R18` (4.7kΩ) Pin 2 |
| **Q2** | `IRLZ44N` | 2 | `D` (Drain) | `R1` (4.7Ω 5W) Pin 2 |
| **Q2** | `IRLZ44N` | 3 | `S` (Source) | `GND` |

---

## 8. Rotary Encoders (SW1, SW2)

| Ref | Pin | Name | Connected To / Net |
| :--- | :--- | :--- | :--- |
| **SW1** | 1 | `A` | `U1` Pin 9 (`G06`), `C1` (100nF) Pin 1 |
| **SW1** | 2 | `C` | `GND` |
| **SW1** | 3 | `B` | `U1` Pin 10 (`G07`), `C2` (100nF) Pin 1 |
| **SW1** | 4 | `GND` | `GND` |
| **SW1** | 5 | `SW` | `U1` Pin 11 (`G08`), `C3` (100nF) Pin 1 |
| **SW2** | 1 | `A` | `U1` Pin 26/27 (check net) / `C4` (100nF) Pin 1 |
| **SW2** | 2 | `C` | `GND` |
| **SW2** | 3 | `B` | `C5` (100nF) Pin 1 |
| **SW2** | 4 | `GND` | `GND` |
| **SW2** | 5 | `SW` | `U1` Pin 15 (`G11`), `C6` (100nF) Pin 1 |

---

## 9. Connectors & Headers (RF1, RF2, H1–H4)

| Ref | Description | Pin | Connected To / Net |
| :--- | :--- | :--- | :--- |
| **RF1** | `HL2-BNC-JE` (CH1) | 5 | `R28` (100kΩ) Pin 2 |
| **RF1** | `HL2-BNC-JE` (CH1) | 1, 2, 3, 4 | `GND` |
| **RF2** | `HL2-BNC-JE` (CH2) | 5 | `R29` (100kΩ) Pin 2 |
| **RF2** | `HL2-BNC-JE` (CH2) | 1, 2, 3, 4 | `GND` |
| **H1** | Battery (`2P`) | 1 (`GND`) | `GND` |
| **H1** | Battery (`2P`) | 2 (`3.7v+`) | `D2` Anode (`A`) |
| **H2** | Ext. Battery (`2P`) | 1 | `U8` Pin 8 (`IN+`), `R2` (0.1Ω 1W) Pin 1 |
| **H2** | Ext. Battery (`2P`) | 2 | `GND` |
| **H3** | Test Probe (`2P`) | 1 (`TEST+`) | `R6` (10kΩ) Pin 1, `R8` (470Ω) Pin 1 |
| **H3** | Test Probe (`2P`) | 2 (`TEST-`) | `GND` |
| **H4** | Logic Analyzer (`5P`) | 1 (`Logic Ch0`) | `R4` (100Ω) Pin 2 |
| **H4** | Logic Analyzer (`5P`) | 2 (`Logic Ch1`) | `R7` (1kΩ) Pin 1 |
| **H4** | Logic Analyzer (`5P`) | 3 (`Logic Ch2`) | `R9` (1kΩ) Pin 1 |
| **H4** | Logic Analyzer (`5P`) | 4 (`Logic Ch3`) | `R10` (1kΩ) Pin 1 |
| **H4** | Logic Analyzer (`5P`) | 5 (`GND`) | `GND` |

---

## 10. Passive Components (Resistors & Capacitors)

### Resistors
| Ref | Value | Pin 1 | Pin 2 |
| :--- | :--- | :--- | :--- |
| **R1** | `4.7r 5W` | `U8` Pin 7 (`IN–`), `R2` Pin 2 | `Q2` Drain (`D`) |
| **R2** | `0.1Ω 1W` | `H2` Pin 1, `U8` Pin 8 (`IN+`) | `U8` Pin 7 (`IN–`), `R1` Pin 1 |
| **R4** | `100Ω` | `U1` Pin 1 (`G00`) / `U2` `T_CS` | `H4` Pin 1 (`Logic Ch0`) |
| **R6** | `10kΩ` | `H3` Pin 1 (`TEST+`) | `U1` Pin 2 (`G01`) |
| **R7** | `1kΩ` | `H4` Pin 2 (`Logic Ch1`) | `R6` Pin 2 / `U1` Pin 2 (`G01`) |
| **R8** | `470Ω` | `H3` Pin 1 (`TEST+`) | `U1` Pin 4 (`G02`) / `R9` |
| **R9** | `1kΩ` | `H4` Pin 3 (`Logic Ch2`) | `U1` Pin 4 (`G02`) |
| **R10** | `1kΩ` | `H4` Pin 4 (`Logic Ch3`) | `U1` Pin 6 (`G04`) / Pin 7 (`G05`) |
| **R17** | `100Ω` | `Q2` Gate (`G`) | `U1` Pin 16 (`G12`), `R18` Pin 2 |
| **R18** | `4.7kΩ` | `GND` | `U1` Pin 16 (`G12`), `R17` Pin 2 |
| **R19** | `1kΩ` | `U1` Pin 17 (`G13`), `R20` Pin 2 | `Q1` Base (`B`) |
| **R20** | `4.7kΩ` | `GND` | `U1` Pin 17 (`G13`), `R19` Pin 1 |
| **R21** | `4.7kΩ` | `VCC` | `U8` Pin 3 (`SDA`), `U1` Pin 19 (`G14`) |
| **R22** | `4.7kΩ` | `VCC` | `U8` Pin 4 (`SCL`), `U1` Pin 20 (`G15`) |
| **R25** | `100Ω` | `U4.1` Pin 1 (`VOUTA`) | `U1` Pin 31 (`G26`) |
| **R26** | `100Ω` | `U4.2` Pin 7 (`VOUTB`) | `U1` Pin 32 (`G27`) |
| **R27** | `1kΩ` | `H3` Pin 1 (`TEST+`) | `U1` Pin 34 (`G28`), `U7` Pin 3 (`K`) |
| **R28** | `100kΩ` | `U4.1` Pin 3 (`VINA+`), `U3` Pin 14 (`AN`) | `RF1` Pin 5 (CH1) |
| **R29** | `100kΩ` | `U4.2` Pin 5 (`VINB+`), `U3` Pin 15 (`BN`) | `RF2` Pin 5 (CH2) |
| **R30** | `20kΩ` | `VCC` / bias rail | `R28` Pin 1 / `U4.1` Pin 3 (`VINA+`) |
| **R31** | `20kΩ` | `VCC` / bias rail | `R29` Pin 1 / `U4.2` Pin 5 (`VINB+`) |
| **R32** | `24.9kΩ` | `U3` Pin 2 (`B0`) | `GND` |
| **R33** | `24.9kΩ` | `U3` Pin 12 (`A0`) | `GND` |

### Capacitors
| Ref | Value | Purpose | Connections |
| :--- | :--- | :--- | :--- |
| **C1** | `100nF` | `SW1` Debounce (A) | `SW1` Pin 1 ↔ `GND` |
| **C2** | `100nF` | `SW1` Debounce (B) | `SW1` Pin 3 ↔ `GND` |
| **C3** | `100nF` | `SW1` Debounce (SW) | `SW1` Pin 5 ↔ `GND` |
| **C4** | `100nF` | `SW2` Debounce (A) | `SW2` Pin 1 ↔ `GND` |
| **C5** | `100nF` | `SW2` Debounce (B) | `SW2` Pin 3 ↔ `GND` |
| **C6** | `100nF` | `SW2` Debounce (SW) | `SW2` Pin 5 ↔ `GND` |
| **C7** | `100nF` | `VREF` Bypass | `U1` Pin 35 (`VREF`) ↔ `GND` |
| **C9** | `10uF` | `VREF` Bulk | `U1` Pin 35 (`VREF`) ↔ `GND` |
| **C10** | `100nF` | `U3` Decoupling | `U3` Pin 16 (`VCC`) ↔ `GND` |
| **C11** | `100nF` | `U8` Decoupling | `U8` Pin 5 (`VS`) ↔ `GND` |
