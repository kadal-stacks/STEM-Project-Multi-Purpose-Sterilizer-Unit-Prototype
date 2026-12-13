# Header

Folder ini disediakan untuk deklarasi fungsi, tipe data, dan konstanta yang dipakai oleh beberapa berkas. Susunannya mengikuti folder [src](../src/README.md).

```text
include/
├── applications/
├── drivers/
└── utils/
```

PlatformIO memasukkan folder ini ke jalur pencarian header, sehingga header dapat dipanggil dengan `#include "drivers/relay.h"`.
