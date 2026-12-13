# Firmware

Folder ini berisi proyek PlatformIO untuk mikrokontroler STC8G1K08A pada papan [STC8_BoxTimer](../hardware/STC8_BoxTimer/README.md).

Status firmware saat ini adalah dalam pengembangan.

## Isi folder

| Folder atau berkas | Fungsi |
|---|---|
| [src](src/README.md) | Kode sumber aplikasi, driver, dan utilitas |
| [include](include/README.md) | Berkas header |
| [lib](lib/README.md) | Pustaka mandiri yang dapat dipakai ulang |
| [test](test/README.md) | Pengujian |
| `platformio.ini` | Konfigurasi build |

## Spesifikasi

| Parameter | Nilai |
|---|---|
| Mikrokontroler | STC8G1K08A-36I |
| Memori program | 8 KB |
| RAM | 256 B internal dan 1 KB XRAM |
| Frekuensi | 11,0592 MHz, nilai bawaan PlatformIO |
| Toolchain | Platform `intel_mcs51` (SDCC), tanpa framework |

## Kompilasi

Perintah berikut dijalankan dari akar repository.

```powershell
pio run -d firmware
```

## Pemrograman

Pemrograman dilakukan melalui adapter USB ke UART yang disambungkan ke konektor J1.

| Pin J1 | Sinyal | Adapter |
|---|---|---|
| 1 | +5V | 5V |
| 2 | P3.0 (RXD) | TXD |
| 3 | P3.1 (TXD) | RXD |
| 4 | GND | GND |

1. Pastikan papan dalam keadaan mati.
2. Jalankan perintah unggah dengan nomor port yang sesuai.
3. Nyalakan papan ketika program menunggu respons chip.

```powershell
pio run -d firmware -t upload --upload-port COM3
```

Jalur UART pada P3.0 dan P3.1 digunakan bersama oleh konektor J1 serta tombol SW1 dan SW2.
