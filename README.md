# STEM Project: Multi-Purpose Sterilizer Unit Prototype

<p align="center">
  <img src="https://img.shields.io/badge/Repository-GitHub-181717?style=flat-square&logo=github&logoColor=white" alt="Repository hosted on GitHub" />
  <img src="https://img.shields.io/badge/Stage-Prototype-0F766E?style=flat-square" alt="Project stage: prototype" />
  <img src="https://img.shields.io/badge/License-Unlicense-64748b?style=flat-square" alt="Project source license: The Unlicense" />
</p>

> A student engineering research project exploring a modular, multi-purpose treatment chamber with an embedded controller. The design and its performance are still under study.

## Prototype

<table>
  <tr>
    <td align="center" width="40%">
      <img src="docs/images/prototype-protoboard.jpeg" alt="Assembled control board with a 16x2 LCD, two push buttons, STC8G1K08A, buzzer, relay and screw terminals" width="260" />
      <br /><sub><b>Control board</b><br />Hand-wired on a 7x9 cm protoboard, December 2026</sub>
    </td>
    <td align="center" width="60%">
      <a href="docs/schematic/STC8_BoxTimer.pdf">
        <img src="docs/schematic/STC8_BoxTimer.png" alt="Schematic of the STC8_BoxTimer control board" width="440" />
      </a>
      <br /><sub><b>STC8_BoxTimer schematic</b><br />Exported from KiCad, select for the PDF</sub>
    </td>
  </tr>
</table>

## Visual references

The photographs below are **real reference images found on Wikimedia Commons**, not images of our prototype. They provide context for existing UV treatment equipment and possible emitter types. Product specifications in a photo must not be taken as the specification for our own design.

<table>
  <tr>
    <td align="center" width="50%">
      <a href="https://commons.wikimedia.org/wiki/File:UV_STERILIZER_BOX_PHILIPS.jpg">
        <img src="https://upload.wikimedia.org/wikipedia/commons/thumb/0/00/UV_STERILIZER_BOX_PHILIPS.jpg/500px-UV_STERILIZER_BOX_PHILIPS.jpg" alt="Photograph of a commercial enclosed UV treatment cabinet" width="300" />
      </a>
      <br /><sub><b>Enclosed UV cabinet</b><br />PT SUM HING INDONESIA · <a href="https://creativecommons.org/licenses/by-sa/4.0/">CC BY-SA 4.0</a></sub>
    </td>
    <td align="center" width="50%">
      <a href="https://commons.wikimedia.org/wiki/File:UV_Sterilisation.jpg">
        <img src="https://upload.wikimedia.org/wikipedia/commons/thumb/3/3c/UV_Sterilisation.jpg/960px-UV_Sterilisation.jpg" alt="UV treatment of pipettes and tips inside a biosafety cabinet" width="300" />
      </a>
      <br /><sub><b>UV treatment in a cabinet</b><br />Orla Keogh · <a href="https://creativecommons.org/licenses/by/4.0/">CC BY 4.0</a></sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="https://commons.wikimedia.org/wiki/File:Germicidal_Lamp_1.jpg">
        <img src="https://upload.wikimedia.org/wikipedia/commons/8/87/Germicidal_Lamp_1.jpg" alt="Photograph of a compact germicidal fluorescent lamp" width="300" />
      </a>
      <br /><sub><b>Germicidal fluorescent lamp</b><br />Atlant · <a href="https://creativecommons.org/licenses/by/2.5/">CC BY 2.5</a></sub>
    </td>
    <td align="center" width="50%">
      <a href="https://commons.wikimedia.org/wiki/File:UV-C_LED_lamp.jpg">
        <img src="https://upload.wikimedia.org/wikipedia/commons/2/23/UV-C_LED_lamp.jpg" alt="Photograph of a UV-C LED module with heatsink and power connection" width="240" />
      </a>
      <br /><sub><b>UV-C LED module</b><br />Morrow363 · <a href="https://creativecommons.org/licenses/by-sa/4.0/">CC BY-SA 4.0</a></sub>
    </td>
  </tr>
</table>

<sub>Image attribution and licensing details are listed in the [component price study](docs/archive/studi-harga-komponen.md#15-sumber-dan-lisensi-gambar). Images are linked from their original Wikimedia Commons files and are not endorsements or proposed final components.</sub>

## Documentation

Each folder has its own README with its contents, specifications and usage. The folder documentation is written in Indonesian.

| Folder | Contents |
|---|---|
| [`hardware/`](hardware/README.md) | KiCad projects and third-party libraries |
| [`hardware/STC8_BoxTimer/`](hardware/STC8_BoxTimer/README.md) | **Current design:** specifications, pin map, connectors and parts list |
| [`firmware/`](firmware/README.md) | PlatformIO project: build, programming and source structure |
| [`docs/`](docs/README.md) | Schematic exports, photos, datasheet and purchase records |
| [`docs/bom.md`](docs/bom.md) | Actual component purchases, Rp144.935 in total |
| [`docs/archive/`](docs/archive/README.md) | Earlier schematics, design notes and the component price study |

> **Hardware note:** the prototype uses the STC8G1K08A-36I in an SOP8 package, mounted on an SOP8-to-DIP8 adapter. Earlier drafts specified the DFN8 package.
>
> **Image policy:** the photographs under *Visual references* are external reference imagery from Wikimedia Commons. They are not images of this prototype and are not endorsements of the project. Attribution and license links are documented in the price study.

## Hardware marks

<p align="center">
  <img src="https://img.shields.io/badge/Selected%20MCU-STC8G1K08A-2563eb?style=flat-square" alt="Selected microcontroller: STC8G1K08A" />
  <img src="https://img.shields.io/badge/Architecture-8051%20(1T)-0F766E?style=flat-square" alt="Architecture: single-clock 8051" />
  <img src="https://img.shields.io/badge/EDA-KiCad%2010-314CB0?style=flat-square&logo=kicad&logoColor=white" alt="Schematic and PCB editor: KiCad 10" />
  <img src="https://img.shields.io/badge/Build-PlatformIO-F5822A?style=flat-square&logo=platformio&logoColor=white" alt="Firmware build system: PlatformIO" />
</p>
<p align="center">
  <img src="https://img.shields.io/badge/Candidate-STC8H1K08-64748b?style=flat-square" alt="Candidate microcontroller, not selected: STC8H1K08" />
  <img src="https://img.shields.io/badge/Candidate-CH32V003-64748b?style=flat-square" alt="Candidate microcontroller, not selected: CH32V003" />
</p>
<p align="center">
  <a href="https://commons.wikimedia.org/wiki/File:RISC-V-logo.svg">
    <img src="https://upload.wikimedia.org/wikipedia/commons/9/9a/RISC-V-logo.svg" alt="RISC-V logo" width="160" />
  </a>
  <br /><sub>STC8H1K08 and CH32V003 were evaluated but not selected. The RISC-V mark identifies the architecture of the CH32V003 candidate only. It does not indicate endorsement by RISC-V.</sub>
</p>

## Current status

**Phase:** prototype. The schematic, component purchasing and protoboard assembly are complete. The firmware and the PCB layout are in development.

### Current design considerations

- Modular removable rack concept for different item sizes.
- STC8G1K08A controller with a 16x2 I2C display, two buttons, a buzzer and one relay output.
- UV-C hardware, ballast/driver, enclosure, interlock, and independent cutoff need careful specification before any powered test.

## Safety and scope

**UV-C radiation and mains voltage can cause serious injury.** Do not operate an exposed UV-C source. Any future prototype must be reviewed for an opaque enclosure, fail-safe door interlock, independent safety cutoff, and appropriate electrical protection. Do not claim sterilization without suitable process and microbiological validation.

This repository is for educational and study-assignment purposes. The prototype is preliminary and is not intended for commercial use.

## License

Original work in this repository is released under [The Unlicense](LICENSE). Files in [`hardware/third-party/`](hardware/third-party/README.md), the STC datasheet and the linked reference images remain under their own terms.
