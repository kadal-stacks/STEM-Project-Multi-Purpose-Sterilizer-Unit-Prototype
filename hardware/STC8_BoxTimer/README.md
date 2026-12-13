# STC8_BoxTimer

Papan kendali ini mengatur lama penyalaan beban melalui satu relay. Rangkaiannya terdiri atas mikrokontroler STC8G1K08A, LCD 16x2, dua tombol, dan satu buzzer.

[![Skematik STC8_BoxTimer](../../docs/schematic/STC8_BoxTimer.png)](../../docs/schematic/STC8_BoxTimer.pdf)

## Isi folder

| Berkas | Fungsi |
|---|---|
| `STC8_BoxTimer.kicad_pro` | Berkas proyek, dibuka pertama kali |
| `STC8_BoxTimer.kicad_sch` | Skematik |
| `STC8_BoxTimer.kicad_pcb` | Tata letak PCB |
| `sym-lib-table`, `fp-lib-table` | Rujukan ke pustaka proyek |
| [Resource](Resource/README.md) | Simbol, footprint, dan model 3D khusus proyek |

## Spesifikasi

| Parameter | Nilai |
|---|---|
| Mikrokontroler | STC8G1K08A-36I, inti 8051 1T, SOP8 pada adapter DIP8 |
| Memori | Flash 8 KB, RAM internal 256 B, XRAM 1 KB |
| Catu daya | 5 V DC melalui J4 |
| Rentang tegangan mikrokontroler | 1,9–5,5 V |
| Tampilan | LCD 16x2 dengan backpack I2C |
| Masukan | 2 tombol dan 1 terminal sakelar luar |
| Keluaran | 1 relay SPDT (kontak NO) dan 1 buzzer |
| Relay | Songle SRD-05VDC-SL-C, koil 5 V |
| Pemrograman | ISP melalui UART pada J1 |
| Bentuk fisik | Protoboard 7x9 cm, dirakit dengan tangan |

## Peta pin

| Pin | Port | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | P5.4 | Buzzer BZ1 | Keluaran buzzer |
| 2 | VCC | +5V | Kapasitor C1 dan C2 |
| 3 | P5.5 | Gate Q1, R8, dan J3 pin 1 | Kendali relay |
| 4 | GND | GND | |
| 5 | P3.0 | J1 pin 2, R3, dan SW1 melalui R5 | RXD saat ISP |
| 6 | P3.1 | J1 pin 3, R4, dan SW2 melalui R6 | TXD saat ISP |
| 7 | P3.2 | SCL LCD dan R2 | Pull-up 4,7 kΩ |
| 8 | P3.3 | SDA LCD dan R1 | Pull-up 4,7 kΩ |

## Konektor

| Ref | Fungsi | Pin 1 | Pin 2 | Pin 3 | Pin 4 |
|---|---|---|---|---|---|
| J1 | ISP | +5V | P3.0 (RXD) | P3.1 (TXD) | GND |
| J2 | Kontak relay | NO | COM | | |
| J3 | Sakelar luar | Gate Q1 dan P5.5 | GND | | |
| J4 | Catu daya | +5V | GND | | |
| A1 | LCD I2C | GND | VCC | SDA | SCL |

Terminal J2 merupakan kontak kering yang tidak mengeluarkan tegangan sendiri.

## Daftar komponen

| Ref | Nilai | Jumlah |
|---|---|---:|
| U1 | STC8G1K08A-36I, SOP8 | 1 |
| A1 | LCD 1602 dengan backpack I2C | 1 |
| K1 | Relay SPDT 5 V | 1 |
| Q1 | 2N7000 | 1 |
| D1 | 1N4001 | 1 |
| R1, R2 | 4,7 kΩ | 2 |
| R3, R4 | 10 kΩ | 2 |
| R5, R6 | 1 kΩ | 2 |
| R8 | 5,1 kΩ | 1 |
| C1 | 0,1 uF | 1 |
| C2 | 10 uF | 1 |
| SW1, SW2 | Tombol tekan | 2 |
| BZ1 | Buzzer | 1 |
| J1 | Header 1x4 | 1 |
| J2, J3, J4 | Terminal sekrup 2 kutub | 3 |

Harga dan asal komponen tercatat pada [rekap pembelian](../../docs/bom.md).

## Cara kerja

### Tombol

SW1 dan SW2 bersifat aktif rendah, dengan pin yang ditarik ke GND ketika tombol ditekan. Pull-up 10 kΩ dan resistor seri 1 kΩ menghasilkan tegangan sekitar 0,45 V pada pin dalam keadaan tersebut.

### Relay

Koil K1 dikendalikan oleh MOSFET Q1 yang menghantar ketika gate bernilai tinggi, sedangkan dioda D1 meredam tegangan balik dari koil. Gate Q1 terhubung ke P5.5, ditarik ke +5V oleh R8, dan dapat dihubungkan ke GND melalui sakelar pada J3.

| Gate Q1 | Relay | Kontak J2 |
|---|---|---|
| Tinggi | Aktif | Tertutup |
| Rendah | Tidak aktif | Terbuka |

### Tampilan dan buzzer

LCD menerima data melalui bus I2C pada P3.2 dan P3.3 dengan pull-up R1 dan R2, sedangkan buzzer BZ1 digerakkan oleh P5.4.
