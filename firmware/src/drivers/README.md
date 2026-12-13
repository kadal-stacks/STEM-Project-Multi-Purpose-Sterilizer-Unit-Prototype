# Drivers

Lapisan ini merupakan satu-satunya bagian yang mengakses register STC8G1K08A dan komponen pada papan.

| Berkas | Fungsi | Pin |
|---|---|---|
| `gpio.c` | Mode pin, pembacaan tombol, dan buzzer | P3.0, P3.1, P5.4 |
| `i2c.c` | I2C master | P3.2, P3.3 |
| `lcd.c` | LCD 16x2 melalui backpack I2C | Melalui `i2c` |
| `relay.c` | Menyalakan dan mematikan relay | P5.5 |
| `timer.c` | Satuan waktu sistem | Timer 0 atau 1 |

## Konfigurasi pin

| Pin | Fungsi | Arah | Tingkat aktif |
|---|---|---|---|
| P3.0 | SW1 | Masukan | Rendah |
| P3.1 | SW2 | Masukan | Rendah |
| P3.2 | SCL | I2C | |
| P3.3 | SDA | I2C | |
| P5.4 | Buzzer | Keluaran | Tinggi |
| P5.5 | Relay | Keluaran | Tinggi |

Skematik dan penjelasan rangkaian tersedia pada [README STC8_BoxTimer](../../../hardware/STC8_BoxTimer/README.md), sedangkan rincian register tersedia pada [manual STC8G](../../../docs/datasheets/README.md).
