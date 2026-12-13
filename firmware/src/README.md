# Kode sumber

Kode dibagi menjadi tiga lapisan agar logika aplikasi tidak bergantung langsung pada register mikrokontroler.

```text
main.c
  └── applications/   Logika alat
        ├── drivers/  Akses perangkat keras
        └── utils/    Fungsi bantu tanpa perangkat keras
```

| Lapisan | Tanggung jawab | Berkas |
|---|---|---|
| `main.c` | Inisialisasi dan loop utama | 1 |
| [applications](applications/README.md) | Keadaan alat, urutan kerja, dan pemantauan | 3 |
| [drivers](drivers/README.md) | Pin, I2C, LCD, relay, dan timer | 5 |
| [utils](utils/README.md) | Debounce tombol | 1 |

Lapisan aplikasi memanggil driver dan utilitas, sedangkan driver tidak bergantung pada kode aplikasi.
