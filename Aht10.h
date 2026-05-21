#ifndef _AHT10_H_
#define _AHT10_H_

#include "sparcommon.h"
#include "wiced_hal_i2c.h"
#include "wiced_rtos.h"
#include "wiced_bt_trace.h"

// ── I2C Address ────────────────────────────────
#define AHT10_ADDR              0x38

// ── Registers ──────────────────────────────────
#define AHT10_INIT_REG          0xE1
#define AHT10_MEASURE_REG       0xAC
#define AHT10_MEASURE_CTRL      0x33
#define AHT10_MEASURE_NOP       0x00
#define AHT10_INIT_CAL_ON       0x08
#define AHT10_STATUS_BUSY       0x80
#define AHT10_STATUS_CAL        0x08

// ── Delays ─────────────────────────────────────
#define AHT10_POWER_ON_DELAY    40    // ms
#define AHT10_CMD_DELAY         10    // ms
#define AHT10_MEASURE_DELAY     80    // ms

// ── API ────────────────────────────────────────
void    aht10_init(void);
uint8_t aht10_read(uint8_t *temp, uint8_t *hum);

#endif // _AHT10_H_