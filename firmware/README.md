# Firmware

PlatformIO project for the STC8G1K08A-36I on the [STC8_BoxTimer](../hardware/README.md) board.

> [!IMPORTANT]
> **All ten `.c` files are empty.** The folders and the build configuration are in place. The project compiles to a 0-byte program, so there is nothing to flash yet.

## Target

| | |
|---|---|
| MCU | STC8G1K08A-36I, 1T 8051 core, SOP8 |
| Flash | 8 KB |
| RAM | 256 B internal + 1 KB XRAM |
| Clock | 11.0592 MHz, the default in the PlatformIO board definition |
| Toolchain | `intel_mcs51` platform (SDCC), no framework |

## Build

Run from the repository root:

```powershell
pio run -d firmware
```

Tested on 13 December 2026 with `intel_mcs51` 2.2.0. SDCC prints warning 190 ("ISO C forbids an empty translation unit") once for each empty file.

## Structure

```text
firmware/
├── platformio.ini
├── include/            Headers
├── lib/                Standalone libraries, none yet
├── src/
│   ├── main.c          Entry point
│   ├── applications/   What the device does
│   ├── drivers/        MCU peripherals and parts on the board
│   └── utils/          Helpers that do not touch the hardware
└── test/               Tests, none yet
```

Calls go downwards only: `applications` uses `drivers` and `utils`, and drivers never call the application. Details for each module are in [src/README.md](src/README.md).

## Pin map

| Pin | Net | Firmware setting |
|---|---|---|
| P3.0 | SW1, ISP RXD | Input, low when pressed |
| P3.1 | SW2, ISP TXD | Input, low when pressed |
| P3.2 | I2C SCL | Open-drain, `I2C_S[1:0] = 00` |
| P3.3 | I2C SDA | Open-drain, `I2C_S[1:0] = 00` |
| P5.4 | Buzzer | Output. Leave the pin as I/O, not reset, when programming |
| P5.5 | Relay gate and J3 | **Open-drain only**, low = relay off |

Three rules come from the circuit:

1. Drive P5.5 low as the first thing `main()` does. Every pin except P3.0 and P3.1 is high-impedance after power-on, and R8 then turns the relay on.
2. Never set P5.5 to push-pull. J3 connects this net to ground, so a push-pull high would short the pin when J3 is closed.
3. Keep `I2C_S` at `00`. The alternative I2C pins are P5.4 and P5.5, which are the buzzer and the relay.

The reasoning and the datasheet background are in [docs/rangkaian.md](../docs/rangkaian.md).

## Programming

You need a USB-to-UART adapter. **Disconnect anything wired to J2 first**, since nothing holds the relay off while the chip is being programmed unless J3 is closed.

| J1 pin | Signal | Adapter |
|---|---|---|
| 1 | +5V | 5V |
| 2 | P3.0 (RXD) | TXD |
| 3 | P3.1 (TXD) | RXD |
| 4 | GND | GND |

```powershell
pio run -d firmware -t upload --upload-port COM3
```

Replace `COM3` with your port. Start the upload with the board unpowered, then switch the power on: the STC bootloader only listens right after a power cycle. Do not press SW1 or SW2 during programming, because they share the serial lines.

Uploading has not been tried on this board. The board definition passes `stc8` to stcgal, while [stcgal's own documentation](https://github.com/grigorig/stcgal/blob/master/doc/USAGE.md) lists the STC8G1 series under `stc8g`. If the upload fails at the handshake, add this to `platformio.ini`:

```ini
board_upload.stcgal_protocol = stc8g
```
