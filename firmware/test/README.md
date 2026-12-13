# Pengujian

Folder ini disediakan untuk pengujian otomatis melalui PlatformIO Test Runner. Setiap kelompok uji ditempatkan pada folder tersendiri dengan awalan `test_`.

```text
test/
└── test_nama_modul/
    └── test_main.c
```

Pengujian dijalankan dari akar repository dengan perintah berikut.

```powershell
pio test -d firmware
```

Panduan lengkap tersedia pada [dokumentasi PlatformIO](https://docs.platformio.org/en/latest/advanced/unit-testing/index.html).
