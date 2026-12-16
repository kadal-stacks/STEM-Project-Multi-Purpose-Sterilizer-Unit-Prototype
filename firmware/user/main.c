#include "fw_hal.h"

#include "constants.h"

static volatile uint8_t state, cursor, dirty;
static volatile uint16_t left;
static volatile uint8_t digit[DIGIT_COUNT] = DEFAULT_DIGITS;
static uint16_t phase, alarm_ms, fraction;
static uint16_t done_phase;
static uint8_t settling, closed;

// Keep the latch low. M1=1, M0=1 sinks through open drain.
// Clearing M0 makes P5.5 an input, letting R8 enable the relay.
#define OFF() (P5M0 |= RELAY_MASK)
#define RELEASE() (P5M0 &= ~RELAY_MASK)

unsigned char __sdcc_external_startup(void) {
    LID_RELAY_PIN = 0;
    P5M1 |= RELAY_MASK;
    OFF();
    return 0;
}

typedef struct {
    uint16_t duration;
    uint8_t bounce, pressed;
} Key;
static Key next, plus;

// Called once per millisecond. A hold consumes the release event.
static uint8_t sample(Key *k, uint8_t down) {
    if (down != k->pressed) {
        if (++k->bounce < DEBOUNCE_MS)
            return NONE;
        k->bounce = 0;
        k->pressed = down;
        if (!down)
            return k->duration < HOLD_MS ? TAP : NONE;
        k->duration = 0;
        return DOWN;
    }
    k->bounce = 0;
    if (down && k->duration < HOLD_MS && ++k->duration == HOLD_MS)
        return LONG;
    return NONE;
}

static void finish(uint8_t result) {
    OFF();
    state = result;
    done_phase = 0;
    alarm_ms = result == DONE ? DONE_TOTAL_MS : CANCEL_MS;
    dirty = 1;
}

void tick(void) __interrupt(TIMER0_VECTOR) {
    static uint8_t armed;
    uint8_t a = sample(&next, !NEXT_PIN);
    uint8_t b = sample(&plus, !PLUS_PIN);
    if (++phase == LID_PERIOD_MS)
        phase = 0;

    if (state == RUN || state == OPEN) {
        if (a == DOWN || b == DOWN) {
            armed = 0;
            finish(STOPPED);
        } else if (settling) {
            --settling;
        } else if (!LID_RELAY_PIN) {
            if (state != OPEN) {
                state = OPEN;
                dirty = 1;
                phase = 0;
            }
            closed = 0;
        } else {
            // Hardware re-energizes immediately on closure. Count high
            // samples even during the alarm's closure confirmation period.
            if (state == OPEN && ++closed >= LID_CONFIRM_MS) {
                state = RUN;
                dirty = 1;
                alarm_ms = RESUME_MS;
            }
            if (++fraction == MS_PER_SECOND) {
                fraction = 0;
                dirty = 1;
                if (--left == 0)
                    finish(DONE);
            }
        }
    } else if (armed) {
        if (next.pressed && plus.pressed)
            armed = 0;
        else if (a == LONG) {
            left = digit[MIN_TENS] * SEC_PER_TEN_MIN +
                   digit[MIN_ONES] * SEC_PER_MIN +
                   digit[SEC_TENS] * DECIMAL_BASE + digit[SEC_ONES];
            armed = 0;
            if (left) {
                fraction = 0;
                settling = RELAY_SETTLE_MS;
                state = RUN;
                alarm_ms = START_MS;
                RELEASE();
            } else
                alarm_ms = INVALID_TIME_MS;
            dirty = 1;
        } else if (a == TAP || b == TAP || b == LONG) {
            state = SETTING;
            if (a == TAP)
                cursor = (cursor + 1) % DIGIT_COUNT;
            else if (b == LONG)
                digit[cursor] = 0;
            else if (++digit[cursor] ==
                     (cursor == SEC_TENS ? SEC_TENS_LIMIT : DECIMAL_BASE))
                digit[cursor] = 0;
            dirty = 1;
        }
    } else if (!next.pressed && !plus.pressed && NEXT_PIN && PLUS_PIN)
        armed = 1;

    if (state == OPEN)
        BUZZER_PIN = phase < LID_BEEP_MS;
    else if (state == DONE) {
        BUZZER_PIN = alarm_ms && done_phase < DONE_BEEP_MS;
        if (++done_phase == DONE_PERIOD_MS)
            done_phase = 0;
    } else
        BUZZER_PIN = alarm_ms != 0;
    if (alarm_ms)
        --alarm_ms;
}

static void gap(void) { SYS_DelayUs(I2C_GAP_US); }

static uint8_t send_byte(uint8_t data_byte) {
    uint8_t i, ack;
    for (i = 0; i < BYTE_BITS; ++i) {
        SDA = !!(data_byte & I2C_MSB);
        gap();
        SCL = 1;
        gap();
        SCL = 0;
        data_byte <<= 1;
    }
    SDA = 1;
    gap();
    SCL = 1;
    gap();
    ack = SCL && !SDA;
    SCL = 0;
    return ack;
}

static uint8_t nibble(uint8_t pins) {
    uint8_t ok;
    pins |= LCD_BACKLIGHT; // backlight
    SDA = 1;
    SCL = 1;
    gap();
    SDA = 0;
    gap();
    SCL = 0;
    ok = send_byte(LCD_WRITE_BYTE) && send_byte(pins) &&
         send_byte(pins | LCD_ENABLE) && send_byte(pins);
    SDA = 0;
    gap();
    SCL = 1;
    gap();
    SDA = 1;
    gap();
    return ok;
}

static uint8_t lcd(uint8_t value, uint8_t rs) {
    return nibble((value & LCD_DATA_MASK) | rs) &&
           nibble((value << NIBBLE_BITS) | rs);
}

static uint8_t init_display(void) {
    SYS_Delay(LCD_POWER_MS);
    if (!nibble(LCD_RESET))
        return 0;
    SYS_Delay(LCD_FIRST_RESET_MS);
    nibble(LCD_RESET);
    SYS_Delay(LCD_NEXT_RESET_MS);
    nibble(LCD_RESET);
    nibble(LCD_ENTER_4BIT);
    return lcd(LCD_4BIT_TWO_LINES, LCD_COMMAND) &&
           lcd(LCD_CURSOR_OFF, LCD_COMMAND) &&
           lcd(LCD_ENTRY_INCREMENT, LCD_COMMAND);
}

static uint8_t display(void) {
    static const char *const titles[] = LCD_TITLES;
    uint8_t s, pos, i, d[DIGIT_COUNT];
    uint16_t t;
    ET0 = 0;
    dirty = 0;
    s = state;
    pos = cursor;
    t = left;
    for (i = 0; i < DIGIT_COUNT; i++)
        d[i] = digit[i];
    ET0 = 1;
    if (s == RUN || s == OPEN || s == DONE) {
        d[MIN_TENS] = t / SEC_PER_TEN_MIN;
        d[MIN_ONES] = t / SEC_PER_MIN % DECIMAL_BASE;
        d[SEC_TENS] = t % SEC_PER_MIN / DECIMAL_BASE;
        d[SEC_ONES] = t % DECIMAL_BASE;
    }
    if (!lcd(LCD_CURSOR_OFF, LCD_COMMAND) || !lcd(LCD_ROW1, LCD_COMMAND))
        return 0;
    for (i = 0; i < LCD_COLUMNS; i++)
        if (!lcd(titles[s][i], LCD_DATA))
            return 0;
    if (!lcd(LCD_ROW2, LCD_COMMAND))
        return 0;
    for (i = 0; i < LCD_COLUMNS; i++) {
        uint8_t ch = ' ';
        if (i == COLON_COL)
            ch = TIME_SEPARATOR;
        else if (i >= TIME_COL && i < TIME_COL + TIME_WIDTH)
            ch = '0' + d[i - TIME_COL - (i > COLON_COL)];
        if (!lcd(ch, LCD_DATA))
            return 0;
    }
    if (s == SETTING || s == STOPPED)
        return lcd(LCD_ROW2 + TIME_COL + pos + (pos >= SEC_TENS),
                   LCD_COMMAND) &&
               lcd(LCD_CURSOR_ON, LCD_COMMAND);
    return 1;
}

void main(void) {
    SYS_SetClock();
    uint8_t ready = 0;
    BUZZER_PIN = 0;
    P5M1 &= ~BUZZER_MASK;
    P5M0 |= BUZZER_MASK;
    P3 |= PORT3_USED;
    P3M1 |= PORT3_USED;
    P3M0 = (P3M0 & ~PORT3_USED) | I2C_MASK;
    TMOD &= ~TIMER0_MODE_MASK;
    AUXR |= TIMER0_1T;
    TL0 = (uint8_t)TIMER0_RELOAD;
    TH0 = TIMER0_RELOAD >> BYTE_BITS;
    dirty = 1;
    ET0 = 1;
    EA = 1;
    TR0 = 1;
    for (;;) {
        if (!ready) {
            ready = init_display();
            dirty = 1;
        }
        if (ready && dirty)
            ready = display();
    }
}
