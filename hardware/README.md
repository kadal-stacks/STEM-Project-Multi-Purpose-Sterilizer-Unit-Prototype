# Hardware

KiCad 10 projects for the controller board.

| Folder | Contents | Status |
|---|---|---|
| [STC8_BoxTimer](STC8_BoxTimer) | Timer controller with MCU, LCD, buttons, buzzer and relay on one board | Current |
| [archive/Multi-Purpose-Sterilizer](archive/Multi-Purpose-Sterilizer) | Carrier board from October and November 2026, plus its SOP8-to-DIP adapter in `SOP8-Cnverter` | Superseded |
| [third-party](third-party) | Downloaded symbols, footprints and adapter boards | Reference |

## STC8_BoxTimer

Open `STC8_BoxTimer/STC8_BoxTimer.kicad_pro`. Project-specific symbols, footprints and 3D models are in `STC8_BoxTimer/Resource` and are referenced through `${KIPRJMOD}`, so the folder can be moved without breaking them. Everything else comes from the standard KiCad 10 libraries.

Checked with `kicad-cli` 10.0 on 13 December 2026:

| Check | Result |
|---|---|
| ERC | 0 errors. 58 warnings, all about the standard libraries not being configured for the command-line run |
| Schematic parity | 0 differences between schematic and PCB |
| DRC | 46 unconnected items, no outline on `Edge.Cuts`, 5 overlapping courtyards |

The PCB file is therefore a placement draft. **It cannot be sent for fabrication.** The working prototype is wired by hand on a 7x9 cm protoboard.

What differs between the photo and the KiCad files:

- The relay on the board is a Songle SRD-05VDC-SL-C. The footprint is for a Hongfa JQC-3FF.
- The board uses two 3-way screw terminals. The schematic has three 2-way ones (J2, J3, J4).

Nobody has recorded which terminal position carries which signal, so check with a multimeter before wiring anything.

## After editing the schematic

Export it again so that the documentation stays in step:

```powershell
& "C:\Program Files\KiCad\10.0\bin\kicad-cli.exe" sch export pdf hardware/STC8_BoxTimer/STC8_BoxTimer.kicad_sch -o docs/schematic/STC8_BoxTimer.pdf
```

Then replace `docs/schematic/STC8_BoxTimer.png`, and update [docs/rangkaian.md](../docs/rangkaian.md) if a pin changed. This matters because it already went wrong once: the JPEG that used to be labelled "Final" showed the relay and buzzer pins the wrong way round.

## What is not tracked

KiCad backups, `.history` folders, lock files and `*.kicad_prl` (personal view settings) are ignored by the root `.gitignore`. Use Git commits for versions worth keeping.
