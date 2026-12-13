# Applications

Lapisan ini menentukan perilaku alat dan menggunakan layanan dari [drivers](../drivers/README.md) serta [utils](../utils/README.md).

| Berkas | Fungsi |
|---|---|
| `controller.c` | Menghubungkan tombol, tampilan, buzzer, dan relay dengan state machine |
| `state_machine.c` | Menyimpan keadaan alat dan aturan perpindahannya |
| `safety_monitor.c` | Mematikan relay ketika terjadi gangguan atau batas waktu terlampaui |
