# Tests

There are no automated tests yet. `debounce` and `state_machine` are the best place to start, because they can be written without touching registers and then tested on a PC. `platformio.ini` would need a `native` environment for that.

## Bench checks

Do these with nothing connected to J2. Write the date and result in the table.

| # | Check | Expected | Result |
|---|---|---|---|
| 1 | Resistance between +5V and GND, unpowered | No short | |
| 2 | Power on with the sources still empty, J3 open | Relay closes (known issue, caused by R8) | |
| 3 | Close J3 | Relay opens | |
| 4 | Power on with firmware that drives P5.5 low | Relay opens as soon as the firmware starts | |
| 5 | Press SW1 and SW2 | P3.0 and P3.1 drop to about 0.5 V | |
| 6 | I2C scan | One device answers; note its address | |

Further reading: [PlatformIO unit testing](https://docs.platformio.org/en/latest/advanced/unit-testing/index.html).
