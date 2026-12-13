# Rangkaian STC8_BoxTimer

Dokumen ini dibuat dari netlist KiCad tanggal 13 Desember 2026. Datasheet yang dirujuk adalah [manual seri STC8G](datasheets/STC8G-en-Datasheet.pdf).

![Skematik STC8_BoxTimer](schematic/STC8_BoxTimer.png)

## Peta pin MCU

U1 adalah STC8G1K08A-36I. Chip yang dibeli berpaket SOP8 dan dipasang lewat adapter ke DIP8. Pinout SOP8, DFN8, dan DIP8 sama.

| Pin | Port | Terhubung ke | Catatan |
|---:|---|---|---|
| 1 | P5.4 | Buzzer BZ1 | Bisa diubah menjadi pin reset lewat opsi ISP. Biarkan sebagai I/O |
| 2 | VCC | +5V | C1 0,1 uF dan C2 10 uF |
| 3 | P5.5 | Gate Q1, R8, dan J3 pin 1 | Pengendali relay |
| 4 | GND | GND | |
| 5 | P3.0 | J1 pin 2, R3, R5 ke SW1 | RXD saat ISP |
| 6 | P3.1 | J1 pin 3, R4, R6 ke SW2 | TXD saat ISP |
| 7 | P3.2 | SCL LCD, R2 | Pull-up 4,7 kΩ |
| 8 | P3.3 | SDA LCD, R1 | Pull-up 4,7 kΩ |

Semua pin I/O sudah terpakai. Kalau nanti butuh sensor pintu atau LED, pilihannya adalah I/O expander di bus I2C atau MCU dengan pin lebih banyak.

## Konektor

| Ref | Fungsi | Pin 1 | Pin 2 | Pin 3 | Pin 4 |
|---|---|---|---|---|---|
| J1 | ISP | +5V | P3.0 (RXD) | P3.1 (TXD) | GND |
| J2 | Kontak relay ("AC Terminal") | NO | COM | | |
| J3 | Sakelar luar ("Switch Terminal") | Gate Q1 / P5.5 | GND | | |
| J4 | Catu daya | +5V | GND | | |
| A1 | LCD I2C | GND | VCC | SDA | SCL |

J2 hanya kontak kering. Terminal ini tidak mengeluarkan tegangan sendiri.

Pada papan asli terpasang dua terminal 3 kutub, sedangkan skematik memakai tiga terminal 2 kutub. Urutan kutubnya belum tercatat, jadi ukur dulu dengan multimeter sebelum menyambung kabel.

## Tombol

SW1 dan SW2 aktif-low. Dengan pull-up 10 kΩ dan resistor seri 1 kΩ, tegangan pin saat tombol ditekan sekitar 0,45 V. Resistor seri itu juga membatasi arus bila tombol tertekan ketika jalur UART sedang dipakai.

Manual STC meminta P3.0, P3.1, dan P3.2 tidak rendah bersamaan saat chip dinyalakan. Kalau ketiganya rendah, chip bisa masuk mode download USB.

## Perilaku relay

**Relay menyala sendiri begitu papan diberi daya.** Ini masalah terpenting pada rancangan sekarang.

Penyebabnya:

1. R8 (5,1 kΩ) menarik gate Q1 ke +5V.
2. Menurut datasheet, semua pin selain P3.0 dan P3.1 berada dalam keadaan high-impedance setelah power-on. Jadi P5.5 tidak menahan gate.
3. Q1 menghantar, koil K1 mendapat arus, dan kontak J2 menutup.

| Kondisi P5.5 | J3 terbuka | J3 tertutup |
|---|---|---|
| Baru menyala atau reset (high-impedance) | Relay **menyala** | Relay mati |
| Firmware menulis 0 | Relay mati | Relay mati |
| Firmware menulis 1, open-drain | Relay menyala | Relay mati |
| Firmware menulis 1, push-pull | Relay menyala | **P5.5 terhubung singkat ke GND** |

Dua akibat lainnya:

- Kabel J3 yang putus terbaca sama seperti J3 terbuka, sehingga relay tetap bisa menyala. Sebagai pengaman, perilakunya terbalik: kabel putus seharusnya mematikan beban.
- P5.5 tidak boleh memakai mode push-pull. Gunakan open-drain.

### Usulan perbaikan

Perbaikan ini belum diterapkan di KiCad maupun di papan:

1. Pindahkan R8 sehingga menjadi pull-down dari gate ke GND. Relay akan mati secara default. Setelah itu P5.5 memakai push-pull dan firmware menulis 1 untuk menyalakan relay.
2. Lepaskan J3 dari gate, lalu pasang seri dengan koil K1 memakai sakelar yang tertutup saat pintu tertutup. Pintu terbuka atau kabel putus akan mematikan koil.

Keduanya harus dikerjakan bersama. Kalau J3 tetap menghubungkan gate ke GND, mode push-pull akan menimbulkan hubung singkat seperti pada tabel.

## Buzzer

BZ1 tersambung langsung dari P5.4 ke GND tanpa transistor atau resistor. Datasheet membatasi arus sekitar 20 mA per pin, menyarankan resistor pembatas, dan menganjurkan total arus chip seri ini tidak lebih dari 35 mA. Tipe dan arus buzzer yang terpasang belum tercatat, jadi ukur dulu. Kalau arusnya mendekati batas itu, tambahkan transistor.

## Bagian AC

Tegangan PLN belum boleh disambungkan ke J2. Alasannya:

- Catatan rancangan [v1.6](archive/schematic-optimized-v1.md) melarang PLN lewat matrix board. Pada papan sekarang, terminal kontak relay bersebelahan dengan terminal 5 V dan jarak antarlubang protoboard hanya 2,54 mm.
- Belum ada sekring, enclosure, atau interlock pintu yang memutus PLN tanpa bergantung pada relay. Kontak relay bisa lengket dalam keadaan tertutup.

Kontak relay sebaiknya dipindah ke modul terpisah yang jarak isolasinya memadai. Minta orang yang kompeten memeriksanya sebelum diberi tegangan.

## Yang belum tercatat

- Alamat I2C backpack LCD.
- Urutan kutub pada terminal biru.
- Tipe dan arus buzzer.
- Apakah kabel papan mengikuti skematik sebelum atau sesudah tukar pin. Periksa kontinuitas dari pin 1 dan pin 3 U1 ke buzzer dan gate Q1 **sebelum menulis driver relay**.

## Riwayat perubahan

Sumber: backup KiCad 7 sampai 12 Desember 2026.

| Waktu | Perubahan |
|---|---|
| 7 Des, 23:20 | Skematik lengkap pertama: relay di P5.4, buzzer di P5.5, ada R7 seri di gate |
| 8 Des, 09:02 | J4 ditambahkan, R7 dihapus, J3 langsung ke gate, sebagian nilai resistor diisi |
| 8 Des, 09:08 | R1 dan R2 diisi 4,7 kΩ |
| 8 Des, antara 09:39 dan 10:01 | Pin ditukar: buzzer ke P5.4, relay ke P5.5 |
