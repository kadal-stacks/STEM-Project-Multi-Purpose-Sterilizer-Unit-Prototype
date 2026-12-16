#ifndef UV_CONSTANTS_H
#define UV_CONSTANTS_H

// Board wiring
#define NEXT_PIN P30
#define PLUS_PIN P31
#define SCL P32
#define SDA P33
#define BUZZER_PIN P54
#define LID_RELAY_PIN P55
#define BUTTON_MASK 0x03
#define I2C_MASK 0x0c
#define PORT3_USED (BUTTON_MASK | I2C_MASK)
#define BUZZER_MASK 0x10
#define RELAY_MASK 0x20

// Timer 0 in 1T mode, one interrupt per millisecond
#define MS_PER_SECOND 1000UL
#define BYTE_BITS 8
#define TIMER0_VECTOR 1
#define TIMER0_MODE_MASK 0x0f
#define TIMER0_1T 0x80
#define TIMER0_RELOAD (65536UL - __CONF_FOSC / MS_PER_SECOND)

enum { SETTING, RUN, OPEN, DONE, STOPPED };
enum { NONE, DOWN, TAP, LONG };
enum { MIN_TENS, MIN_ONES, SEC_TENS, SEC_ONES, DIGIT_COUNT };
#define DEFAULT_DIGITS {0, 5, 0, 0}
#define DECIMAL_BASE 10u
#define SEC_PER_MIN 60u
#define SEC_PER_TEN_MIN (DECIMAL_BASE * SEC_PER_MIN)
#define SEC_TENS_LIMIT (SEC_PER_MIN / DECIMAL_BASE)
#define HOLD_MS 800
#define DEBOUNCE_MS 25
#define RELAY_SETTLE_MS 1
#define LID_CONFIRM_MS 50

// Buzzer patterns
#define START_MS 150
#define RESUME_MS 120
#define CANCEL_MS 300
#define INVALID_TIME_MS 400
#define LID_PERIOD_MS MS_PER_SECOND
#define LID_BEEP_MS 250
#define DONE_PERIOD_MS 500
#define DONE_BEEP_MS 300
#define DONE_COUNT 3
#define DONE_TOTAL_MS (DONE_COUNT * DONE_PERIOD_MS)

// PCF8574 and HD44780
#define LCD_ADDR 0x27
#define LCD_WRITE_BYTE (LCD_ADDR << 1)
#define I2C_GAP_US 6
#define I2C_MSB 0x80
#define LCD_BACKLIGHT 0x08
#define LCD_ENABLE 0x04
#define LCD_COMMAND 0
#define LCD_DATA 0x01
#define LCD_DATA_MASK 0xf0
#define NIBBLE_BITS 4
#define LCD_POWER_MS 60
#define LCD_FIRST_RESET_MS 6
#define LCD_NEXT_RESET_MS 2
#define LCD_RESET 0x30
#define LCD_ENTER_4BIT 0x20
#define LCD_4BIT_TWO_LINES 0x28
#define LCD_CURSOR_OFF 0x0c
#define LCD_CURSOR_ON 0x0e
#define LCD_ENTRY_INCREMENT 0x06
#define LCD_ROW1 0x80
#define LCD_ROW2 0xc0
#define LCD_COLUMNS 16
#define TIME_WIDTH (DIGIT_COUNT + 1)
#define TIME_COL ((LCD_COLUMNS - TIME_WIDTH) / 2)
#define COLON_COL (TIME_COL + SEC_TENS)
#define TIME_SEPARATOR ':'
#define LCD_TITLES { "SET  Hold1=start", "UV ON  Tap=stop ", "LID OPEN Tap=off", \
                     "DONE Hold1=start", "STOP Hold1=start" }

#endif
