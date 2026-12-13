# Daftar komponen dan pembelian

Total belanja: **Rp144.935**, sesuai laporan per 8 Desember 2026.

## Komponen pada skematik

Diambil dari `STC8_BoxTimer.kicad_sch`.

| Ref | Nilai | Jumlah | Asal |
|---|---|---:|---|
| U1 | STC8G1K08A-36I, SOP8 | 1 | Dibeli, dengan adapter SOP8 ke DIP |
| A1 | LCD 1602 + backpack I2C | 1 | Dibeli |
| K1 | Relay SPDT 5 V | 1 | Dibeli (Songle), 1 cadangan |
| Q1 | 2N7000 | 1 | Stok pribadi/lab |
| D1 | 1N4001 | 1 | Stok pribadi/lab |
| R1, R2 | 4,7 kΩ | 2 | Stok pribadi/lab |
| R3, R4 | 10 kΩ | 2 | Stok pribadi/lab |
| R5, R6 | 1 kΩ | 2 | Stok pribadi/lab |
| R8 | 5,1 kΩ | 1 | Stok pribadi/lab |
| C1 | 0,1 uF | 1 | Stok pribadi/lab |
| C2 | 10 uF | 1 | Stok pribadi/lab |
| SW1, SW2 | Push button | 2 | Stok pribadi/lab |
| BZ1 | Buzzer | 1 | Stok pribadi/lab |
| J1 | Header 1x4 | 1 | Tidak disebut di laporan |
| J2, J3, J4 | Terminal sekrup 2 kutub | 3 | Lihat catatan di bawah |

## Rekap pembelian

### RajaCell Bekasi (Shopee)

| Barang | Jumlah | Subtotal |
|---|---:|---:|
| LCD 1602 biru + backpack I2C | 1 | Rp34.222 |
| Relay Songle 5 V 10 A 5 pin | 2 | Rp8.512 |
| Protoboard 7x9 cm | 1 | Rp4.646 |
| MOSFET P-channel SI2301 A1SHB | 5 | Rp2.690 |
| Terminal block hijau KF350 2 pin | 2 | Rp2.648 |
| Soket konektor XH 4P | 1 | Rp2.452 |
| Pin header female 1x40 | 1 | Rp1.961 |
| PCB adapter SOP8 | 1 | Rp821 |
| Subtotal produk | | Rp57.952 |
| Ongkir | | Rp3.500 |
| Voucher | | -Rp1.160 |
| Biaya layanan | | Rp1.136 |
| **Total** | | **Rp61.428** |

### Syalis Electrical Store (Shopee)

| Barang | Jumlah | Subtotal |
|---|---:|---:|
| STC8G1K08A-36I SOP-8 | 1 | Rp7.300 |
| Konektor JST XH2 PCB 3 pin | 2 | Rp6.800 |
| Konektor JST XH 4 pin, isi 10 | 1 | Rp6.300 |
| Konektor JST XH 3 pin, isi 10 | 1 | Rp5.800 |
| **Total menurut laporan** | | **Rp26.158** |

Jumlah keempat barang ini Rp26.200. Selisih Rp42 tidak dijelaskan di laporan.

### Tokopedia

| Barang | Jumlah | Subtotal |
|---|---:|---:|
| Spacer kuningan M3 | 4 | Rp6.844 |
| Modul power supply DC 5 V | 1 | Rp17.777 |
| Lampu UV BLB 15 W E27 + fitting keramik E27 | 1 set | Rp32.728 |
| **Total** | | **Rp57.349** |

Sumber: [gambar laporan pembelian](images/laporan-pembelian-komponen.jpeg). Laporan menulis tipe MCU sebagai "STC8G1K08A-361", yang seharusnya 36I.

## Lampu BLB bukan lampu UV-C

BLB berarti *blacklight blue*. Lampu ini memancarkan UV-A di sekitar 365 nm, biasanya dipakai untuk efek fluoresensi atau memeriksa uang. Lampu germisida memancarkan UV-C di sekitar 254 nm, dan panjang gelombang itulah yang merusak DNA mikroorganisme.

Dengan lampu ini, alat belum bisa dipakai untuk sterilisasi atau disinfeksi, berapa pun lama waktunya diatur. Lampu BLB masih berguna untuk menguji timer dan relay setelah masalah di [rangkaian.md](rangkaian.md#bagian-ac) selesai.

Mengganti ke UV-C tidak cukup dengan menukar bohlam. Enclosure harus buram dan pintunya butuh interlock, karena UV-C melukai mata dan kulit.

## Catatan

- SI2301 tidak dipakai di skematik akhir. Driver relay memakai 2N7000.
- Terminal yang tampak di foto berwarna biru dan 3 kutub, berbeda dari KF350 hijau 2 pin di laporan. Asal terminal biru belum tercatat.
- Konektor XH tidak ada di skematik akhir.

Yang belum dibeli atau belum tercatat: enclosure, sakelar interlock pintu, sekring, kabel AC, dan adapter USB ke UART untuk pemrograman.

Perkiraan harga sebelum pembelian ada di [studi harga Oktober 2026](archive/studi-harga-komponen.md).
