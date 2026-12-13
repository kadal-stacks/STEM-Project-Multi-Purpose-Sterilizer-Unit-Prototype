# Source modules

Every file here is still empty. The roles below are the plan implied by the file names and the circuit. Update the status when a module works on the board.

| File | Planned role | Hardware | Status |
|---|---|---|---|
| `main.c` | Put the relay in a safe state, initialise, run the main loop | | Empty |
| `applications/controller.c` | Connect buttons, display, buzzer and relay to the state machine | | Empty |
| `applications/state_machine.c` | Device states and the transitions between them | | Empty |
| `applications/safety_monitor.c` | Turn the relay off on a fault or timeout | | Empty |
| `drivers/gpio.c` | Pin modes, buttons and buzzer | P3.0, P3.1, P5.4 | Empty |
| `drivers/i2c.c` | I2C master | P3.2, P3.3 | Empty |
| `drivers/lcd.c` | 16x2 LCD through the I2C backpack | Uses `i2c` | Empty |
| `drivers/relay.c` | Relay on and off | P5.5 | Empty |
| `drivers/timer.c` | System tick | Timer 0 or 1 | Empty |
| `utils/debounce.c` | Button debouncing | None | Empty |

## Suggested order

1. `gpio` and `relay`, then check with a multimeter that the relay drops out right after reset.
2. `timer` and `debounce`.
3. `i2c`, then `lcd`. The backpack's I2C address has not been recorded, so scan for it first.
4. `state_machine`, `controller` and `safety_monitor`.

`safety_monitor` is ordinary software. It cannot replace a hardware interlock.

## Conventions

- Each module gets a header with the same name under `include/`, for example `include/drivers/relay.h`.
- Prefix public functions with the module name, for example `relay_off()`.
- Only code in `drivers/` touches the special function registers.
- The chip has 8 KB of flash. Check the size that `pio run` prints after each module.
