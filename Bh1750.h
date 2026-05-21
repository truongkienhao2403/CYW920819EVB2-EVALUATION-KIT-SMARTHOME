#ifndef _BH1750_H_
#define _BH1750_H_

#include "sparcommon.h"
#include "wiced_hal_i2c.h"
#include "wiced_rtos.h"
#include "wiced_bt_trace.h"
#include "wiced_hal_gpio.h"
#include "hello_sensor.h"

// ── I2C Address ────────────────────────────────
#define BH1750_ADDR             0x23  // ADDR pin = GND
// #define BH1750_ADDR          0x5C  // ADDR pin = VCC

// ── Commands ───────────────────────────────────
#define BH1750_POWER_ON         0x01
#define BH1750_POWER_OFF        0x00
#define BH1750_RESET            0x07
#define BH1750_CONT_HRES        0x10  // Continuous High Resolution ~1 lux
#define BH1750_CONT_HRES2       0x11  // Continuous High Resolution2 ~0.5 lux
#define BH1750_CONT_LRES        0x13  // Continuous Low Resolution ~4 lux

// ── Thresholds ─────────────────────────────────
#define LIGHT_THRESHOLD_LOW     50    // < 50 lux  → bật đèn sân
#define LIGHT_THRESHOLD_HIGH    100   // > 100 lux → tắt đèn sân (hysteresis)

// ── GPIO đèn sân ───────────────────────────────
#define OUTDOOR_LIGHT_GPIO      WICED_P34

// ── Error value ────────────────────────────────
#define BH1750_ERROR            0xFFFF

// ── API ────────────────────────────────────────
void     bh1750_init(void);
uint16_t bh1750_read_lux(void);
void     outdoor_light_update(uint16_t lux);
uint8_t  outdoor_light_get_state(void);

#endif // _BH1750_H_