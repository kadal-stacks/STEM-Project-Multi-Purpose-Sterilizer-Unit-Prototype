# Multi-Purpose-Sterilizer

Proyek ini merupakan papan carrier pertama yang diselesaikan pada 4 November 2026. Mikrokontroler dipasang melalui soket pin, sedangkan LCD dan sensor disambungkan melalui konektor JST.

## Isi folder

| Berkas atau folder | Fungsi |
|---|---|
| `Multi-Purpose-Sterilizer.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Proyek, skematik, dan PCB |
| `Multi-Purpose-Sterilizer.step` | Model 3D papan |
| `Library.pretty` | Footprint adapter SOP8 ke DIP8 |
| [SOP8-Cnverter](SOP8-Cnverter/README.md) | Proyek adapter SOP8 ke DIP8 |

## Spesifikasi

| Parameter | Nilai |
|---|---|
| Ukuran papan | 68,58 x 43,18 mm |
| Jalur | Satu sisi, pada lapisan tembaga bawah |
| Catu daya | 5 V DC |
| Keluaran | 1 relay SRD dengan 2 terminal beban paralel |
| Driver relay | MOSFET N-channel TO-220, resistor gate 220 Ω, pull-down 10 kΩ |
| Antarmuka | I2C untuk LCD dan sensor, serta konektor 3 pin untuk tombol |

Gambar rancangan tersedia sebagai [skematik](../../../docs/archive/schematic-multi-purpose-sterilizer-2026-11.jpeg) dan [render PCB](../../../docs/archive/pcb-render-multi-purpose-sterilizer-2026-11.png).
