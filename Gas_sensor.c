#include "gas_sensor.h"

// ── Extern notify buffer ───────────────────────
extern char hello_sensor_char_notify_value[];

// ── Internal state ─────────────────────────────
static uint16_t gas_baseline        = 0;
static uint16_t gas_threshold       = 0;
static uint8_t  gas_calibrated      = 0;
static uint8_t  gas_warmup_count    = 0;
static uint32_t gas_baseline_sum    = 0;
static uint8_t  gas_baseline_samples = 0;
static uint8_t  gas_danger_state    = 0;

// ── Init ───────────────────────────────────────
void gas_sensor_init(void)
{
    wiced_hal_adc_init();
    WICED_BT_TRACE("Gas sensor init, warming up %d seconds...\n",
        GAS_WARMUP_SECONDS);
}

// ── Update — gọi mỗi giây ─────────────────────
void gas_sensor_update(void)
{
    uint16_t mv = wiced_hal_adc_read_voltage(GAS_ADC_PIN);

    // ── Warm-up / Calibration phase ────────────
    if(!gas_calibrated)
    {
        gas_warmup_count++;
        gas_baseline_sum += mv;
        gas_baseline_samples++;

        WICED_BT_TRACE("Gas warmup [%d/%d]: %d mV\n",
            gas_warmup_count, GAS_WARMUP_SECONDS, mv);

        // Gửi G:CA lên BLE trong lúc calibrate
        hello_sensor_char_notify_value[12] = ' ';
        hello_sensor_char_notify_value[13] = 'G';
        hello_sensor_char_notify_value[14] = ':';
        hello_sensor_char_notify_value[15] = 'C';
        hello_sensor_char_notify_value[16] = 'A';
        hello_sensor_char_notify_value[17] = 0;

        if(gas_warmup_count >= GAS_WARMUP_SECONDS)
        {
            gas_baseline  = gas_baseline_sum / gas_baseline_samples;
            gas_threshold = gas_baseline + GAS_DANGER_OFFSET;
            gas_calibrated = 1;
            WICED_BT_TRACE("Gas calibrated! Baseline=%d mV Threshold=%d mV\n",
                gas_baseline, gas_threshold);
        }
        return;
    }

    // ── Normal operation ───────────────────────
    gas_danger_state = (mv > gas_threshold) ? 1 : 0;

    WICED_BT_TRACE("Gas: %d mV (base=%d thr=%d) %s\n",
        mv, gas_baseline, gas_threshold,
        gas_danger_state ? "DANGER!" : "OK");

    // Append G:OK / G:!! vào BLE notify string
    hello_sensor_char_notify_value[12] = ' ';
    hello_sensor_char_notify_value[13] = 'G';
    hello_sensor_char_notify_value[14] = ':';
    hello_sensor_char_notify_value[15] = gas_danger_state ? '!' : 'O';
    hello_sensor_char_notify_value[16] = gas_danger_state ? '!' : 'K';
    hello_sensor_char_notify_value[17] = 0;
}

// ── Getters ────────────────────────────────────
uint8_t gas_sensor_is_calibrated(void)
{
    return gas_calibrated;
}

uint8_t gas_sensor_is_danger(void)
{
    return gas_danger_state;
}