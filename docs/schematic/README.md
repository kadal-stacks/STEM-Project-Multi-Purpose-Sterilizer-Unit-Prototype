# Hasil ekspor skematik

Berkas di folder ini dihasilkan dari `STC8_BoxTimer.kicad_sch` agar skematik dapat dibaca tanpa KiCad. Berkas sumbernya berada pada [proyek KiCad](../../hardware/STC8_BoxTimer/README.md).

| Berkas | Kegunaan |
|---|---|
| [STC8_BoxTimer.pdf](STC8_BoxTimer.pdf) | Dicetak atau diperbesar |
| [STC8_BoxTimer.png](STC8_BoxTimer.png) | Ditampilkan pada README |

PDF dapat diekspor ulang dari akar repository dengan perintah berikut.

```powershell
& "C:\Program Files\KiCad\10.0\bin\kicad-cli.exe" sch export pdf hardware/STC8_BoxTimer/STC8_BoxTimer.kicad_sch -o docs/schematic/STC8_BoxTimer.pdf
```

Berkas PNG dibuat dari PDF tersebut dengan resolusi 170 dpi.
