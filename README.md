# Multi-Purpose Sterilizer Unit Prototype

A student STEM project: a timer controller for a UV treatment box, built around an STC8G1K08A 8051 microcontroller, a 16x2 I2C LCD and a 5 V relay. The control board is soldered on a 7x9 cm protoboard. The firmware has not been written yet.

<p align="center">
  <img src="docs/images/prototype-protoboard.jpeg" alt="Assembled control board: 16x2 LCD, green and grey push buttons, STC8G1K08A on an SOP8 adapter, buzzer, relay and screw terminals on a 7x9 cm protoboard" width="420" />
  <br /><sub>The assembled control board, December 2026</sub>
</p>

> [!WARNING]
> **Do not connect mains voltage or a lamp to this board yet.** The relay closes at power-up before any firmware runs, there is no independent door interlock, and the relay contacts share a protoboard with the 5 V circuit. See [open issues](#open-issues).

## Status

Last reviewed 13 December 2026.

| Part | Status | Where |
|---|---|---|
| Schematic | Done (`STC8_BoxTimer`). ERC reports 0 errors | [hardware/STC8_BoxTimer](hardware/STC8_BoxTimer) |
| Control board | Soldered on protoboard. No test results recorded | [photo](docs/images/prototype-protoboard.jpeg) |
| PCB layout | Footprints placed only: no tracks, no board outline | [hardware/README.md](hardware/README.md) |
| Components | Bought, Rp144.935 in total | [docs/bom.md](docs/bom.md) |
| Firmware | Folder structure and build configuration only. Every source file is empty | [firmware/README.md](firmware/README.md) |
| Lamp | 15 W BLB bulb bought. This is UV-A, which is not germicidal | [docs/bom.md](docs/bom.md#lampu-blb-bukan-lampu-uv-c) |
| Enclosure and interlock | Not started | |

## Circuit

| Block | Part | MCU pins |
|---|---|---|
| Controller | STC8G1K08A-36I, SOP8 on a DIP adapter, 5 V | |
| Display | LCD 1602 with I2C backpack | P3.3 (SDA), P3.2 (SCL) |
| Buttons | SW1, SW2, shared with the ISP header | P3.0, P3.1 |
| Buzzer | BZ1 | P5.4 |
| Relay | K1, switched by a 2N7000 | P5.5 |
| External switch | J3, forces the relay off when closed | P5.5 (same net) |

![STC8_BoxTimer schematic](docs/schematic/STC8_BoxTimer.png)

The full pin map, connector pinouts and relay behaviour are in [docs/rangkaian.md](docs/rangkaian.md) (in Indonesian). A [PDF of the schematic](docs/schematic/STC8_BoxTimer.pdf) is also available.

## Getting started

Open the hardware: install KiCad 10 and open `hardware/STC8_BoxTimer/STC8_BoxTimer.kicad_pro`.

Build the firmware with [PlatformIO](https://platformio.org/):

```powershell
pio run -d firmware
```

This succeeds today but produces a 0-byte program, because the sources are empty. Programming steps are in [firmware/README.md](firmware/README.md).

## Repository layout

```text
.
├── docs/                   Documentation, in Indonesian
│   ├── rangkaian.md        Pin map, connectors, relay behaviour
│   ├── bom.md              Circuit parts and what was actually bought
│   ├── schematic/          PDF and PNG exported from KiCad
│   ├── images/             Prototype photo, purchase report
│   ├── datasheets/         STC8G series manual
│   └── archive/            Superseded drafts and the early price study
├── hardware/
│   ├── STC8_BoxTimer/      Current KiCad project
│   ├── archive/            Previous KiCad project
│   └── third-party/        Downloaded symbols, footprints and adapters
└── firmware/               PlatformIO project for the STC8G1K08A
```

## Open issues

1. **The relay is on by default.** R8 pulls the gate of Q1 up to 5 V, and P5.5 is high-impedance after power-on, so K1 closes until firmware drives the pin low. [Details and suggested fix](docs/rangkaian.md#perilaku-relay).
2. **There is no independent interlock.** J3 only acts on the relay coil. It does not help if the relay contacts weld shut, and a broken J3 wire leaves the relay free to turn on.
3. **Mains and 5 V share the protoboard.** J2 ("AC Terminal") is on the same board as the low-voltage circuit, which the [earlier design notes](docs/archive/schematic-optimized-v1.md#6-batas-subsistem-ac--uv-c) ruled out.
4. **The purchased lamp is not germicidal.** BLB lamps emit UV-A around 365 nm. Germicidal lamps emit UV-C around 254 nm.
5. **The firmware is empty**, and the board has no recorded test results.

## Safety and scope

Mains voltage can kill, and UV-C injures eyes and skin. Before any powered lamp test, the box needs an opaque enclosure, a mains-rated door interlock that works without the microcontroller, and a review by a competent person.

This is an educational prototype. Nothing here shows that it sterilizes or disinfects anything, and it must not be used to treat medical instruments, food utensils or anything else that has to be sterile.

## License

Original work in this repository is released under [The Unlicense](LICENSE). The files in [hardware/third-party](hardware/third-party/README.md) and the STC datasheet belong to their respective owners.
