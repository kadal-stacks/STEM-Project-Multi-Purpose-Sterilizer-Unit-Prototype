# Headers

Project headers go here, in the same layout as `src/`:

```text
include/
├── applications/
├── drivers/
└── utils/
```

PlatformIO adds this folder to the include path, so a driver header is included with `#include "drivers/relay.h"`. There are no headers yet.

Code inside `lib/` does not see this folder by default. A library has to carry its own headers.
