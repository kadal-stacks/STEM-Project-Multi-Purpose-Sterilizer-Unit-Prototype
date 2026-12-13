# Libraries

This folder is for code that could be used in another project as it is. It is empty: the modules for this board are in [src/drivers](../src/README.md).

Give each library its own folder:

```text
lib/
└── example_library/
    ├── library.json
    ├── README.md
    ├── include/    Public headers
    └── src/
```

PlatformIO finds and builds libraries here automatically. A driver is worth moving from `src/drivers/` once it no longer depends on this board's pins. `lcd` and `debounce` are the likeliest candidates.

Further reading: [PlatformIO guide to creating libraries](https://docs.platformio.org/en/latest/librarymanager/creating.html).
