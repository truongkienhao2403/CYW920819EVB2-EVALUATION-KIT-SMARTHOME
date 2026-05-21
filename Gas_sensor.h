#ifndef _GAS_SENSOR_H_
#define _GAS_SENSOR_H_

#include "sparcommon.h"
#include "wiced_hal_adc.h"
#include "wiced_hal_gpio.h"
#include "wiced_rtos.h"
#include "wiced_bt_trace.h"

// ── ADC Pin ────────────────────────────────────
#define GAS_ADC_PIN             ADC_INPUT_P8  // P08 = A0 trên Arduino header

// ── Calibration ────────────────────────────────
#define GAS_WARMUP_SECONDS      30    // giây warm-up trước khi calibrate
#define GAS_DANGER_OFFSET       600   // mV trên baseline = nguy hiểm

// ── API ────────────────────────────────────────
void    gas_sensor_init(void);
void    gas_sensor_update(void);
uint8_t gas_sensor_is_calibrated(void);
uint8_t gas_sensor_is_danger(void);

#endif // _GAS_SENSOR_H_