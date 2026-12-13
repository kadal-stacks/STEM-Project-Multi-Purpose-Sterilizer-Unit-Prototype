# Hardware

Folder ini memuat seluruh berkas perancangan elektronik proyek, yaitu skematik, tata letak PCB, serta pustaka komponen. Semua proyek dibuat dengan KiCad 10.

## Isi folder

| Folder | Fungsi | Status |
|---|---|---|
| [STC8_BoxTimer](STC8_BoxTimer/README.md) | Papan kendali utama beserta spesifikasinya | Aktif |
| [archive](archive/README.md) | Rancangan papan sebelumnya | Digantikan |
| [third-party](third-party/README.md) | Simbol, footprint, dan adapter dari pihak lain | Referensi |

## Cara membuka

1. Pasang KiCad 10 beserta pustaka bawaannya.
2. Buka `STC8_BoxTimer/STC8_BoxTimer.kicad_pro`.

Pustaka khusus proyek dirujuk melalui `${KIPRJMOD}`, sehingga repository dapat dipindahkan tanpa memutus rujukan komponen.
