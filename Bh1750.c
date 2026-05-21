#include "bh1750.h"

// ── Internal state ─────────────────────────────
static uint8_t outdoor_light_state = 0;  // 0=off, 1=on

// ── Extern notify buffer ───────────────────────
extern char hello_sensor_char_notify_value[];

// ── Init ───────────────────────────────────────
void bh1750_init(void)
{
    // Power on
    uint8_t cmd = BH1750_POWER_ON;
    wiced_hal_i2c_write(&cmd, 1, BH1750_ADDR);
    wiced_rtos_delay_milliseconds(10, KEEP_THREAD_ACTIVE);

    // Set continuous high resolution mode
    cmd = BH1750_CONT_HRES;
    wiced_hal_i2c_write(&cmd, 1, BH1750_ADDR);

    // Đợi measurement đầu tiên hoàn thành (~180ms)
    wiced_rtos_delay_milliseconds(180, KEEP_THREAD_ACTIVE);

    // Init GPIO đèn sân — off mặc định (active LOW)
    wiced_hal_gpio_configure_pin(OUTDOOR_LIGHT_GPIO,
        GPIO_OUTPUT_ENABLE, GPIO_PIN_OUTPUT_HIGH);

    WICED_BT_TRACE("BH1750 init done\n");
}

// ── Read lux ───────────────────────────────────
uint16_t bh1750_read_lux(void)
{
    uint8_t data[2] = {0};

    if(wiced_hal_i2c_read(data, 2, BH1750_ADDR) != I2CM_SUCCESS)
    {
        WICED_BT_TRACE("BH1750: i2c read fail\n");
        return BH1750_ERROR;
    }

    // Raw = (MSB << 8) | LSB
    // Lux = raw / 1.2  →  lux = raw * 10 / 12
    uint16_t raw = ((uint16_t)data[0] << 8) | data[1];
    uint16_t lux = (uint16_t)(raw * 10 / 12);

    return lux;
}

// ── Auto control + BLE notify ──────────────────
void outdoor_light_update(uint16_t lux)
{
    if(lux == BH1750_ERROR) return;

    WICED_BT_TRACE("Light: %d lux, outdoor=%d\n", lux, outdoor_light_state);

    // Hysteresis control
    if(!outdoor_light_state && lux < LIGHT_THRESHOLD_LOW)
    {
        outdoor_light_state = 1;
        wiced_hal_gpio_set_pin_output(OUTDOOR_LIGHT_GPIO, GPIO_PIN_OUTPUT_LOW);
        WICED_BT_TRACE("Outdoor light AUTO ON (%d lux)\n", lux);
    }
    else if(outdoor_light_state && lux > LIGHT_THRESHOLD_HIGH)
    {
        outdoor_light_state = 0;
        wiced_hal_gpio_set_pin_output(OUTDOOR_LIGHT_GPIO, GPIO_PIN_OUTPUT_HIGH);
        WICED_BT_TRACE("Outdoor light AUTO OFF (%d lux)\n", lux);
    }

    // Append lux vào BLE notify string — format: " L:xxxx"
    // Vị trí 18-25 (sau G:OK/G:!!)
    uint16_t l = (lux > 9999) ? 9999 : lux;

    hello_sensor_char_notify_value[18] = ' ';
    hello_sensor_char_notify_value[19] = 'L';
    hello_sensor_char_notify_value[20] = ':';
    hello_sensor_char_notify_value[21] = (l / 1000) + '0';
    hello_sensor_char_notify_value[22] = ((l % 1000) / 100) + '0';
    hello_sensor_char_notify_value[23] = ((l % 100)  / 10)  + '0';
    hello_sensor_char_notify_value[24] = (l % 10) + '0';
    hello_sensor_char_notify_value[25] = 0;
}

// ── Getter ─────────────────────────────────────
uint8_t outdoor_light_get_state(void)
{
    return outdoor_light_state;
}