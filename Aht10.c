#include "aht10.h"

// ── Init ───────────────────────────────────────
void aht10_init(void)
{
    // Power on delay
    wiced_rtos_delay_milliseconds(AHT10_POWER_ON_DELAY, KEEP_THREAD_ACTIVE);

    // Init calibration: 0xE1, 0x08, 0x00
    uint8_t cmd[3] = {AHT10_INIT_REG, AHT10_INIT_CAL_ON, AHT10_MEASURE_NOP};
    wiced_hal_i2c_write(cmd, 3, AHT10_ADDR);

    wiced_rtos_delay_milliseconds(AHT10_CMD_DELAY, KEEP_THREAD_ACTIVE);

    // Kiểm tra calibration bit
    uint8_t status = 0;
    wiced_hal_i2c_read(&status, 1, AHT10_ADDR);

    if(status & AHT10_STATUS_CAL)
        WICED_BT_TRACE("AHT10 init OK, calibrated\n");
    else
        WICED_BT_TRACE("AHT10 init FAIL, not calibrated\n");
}

// ── Read temperature & humidity ────────────────
uint8_t aht10_read(uint8_t *temp, uint8_t *hum)
{
    // Trigger measurement: 0xAC, 0x33, 0x00
    uint8_t cmd[3] = {AHT10_MEASURE_REG, AHT10_MEASURE_CTRL, AHT10_MEASURE_NOP};
    wiced_hal_i2c_write(cmd, 3, AHT10_ADDR);

    // Đợi đo xong
    wiced_rtos_delay_milliseconds(AHT10_MEASURE_DELAY, KEEP_THREAD_ACTIVE);

    // Kiểm tra busy bit
    uint8_t status = 0;
    wiced_hal_i2c_read(&status, 1, AHT10_ADDR);
    if(status & AHT10_STATUS_BUSY)
    {
        WICED_BT_TRACE("AHT10: busy, wait extra 10ms\n");
        wiced_rtos_delay_milliseconds(AHT10_CMD_DELAY, KEEP_THREAD_ACTIVE);
    }

    // Đọc 6 byte data
    uint8_t data[6] = {0};
    if(wiced_hal_i2c_read(data, 6, AHT10_ADDR) != I2CM_SUCCESS)
    {
        WICED_BT_TRACE("AHT10: i2c read fail\n");
        return 0;
    }

    // Check busy lần cuối
    if(data[0] & AHT10_STATUS_BUSY)
    {
        WICED_BT_TRACE("AHT10: still busy\n");
        return 0;
    }

    // Parse data:
    // Humidity  (20 bit): data[1..3] MSB
    // Temp      (20 bit): data[3..5] LSB
    uint32_t raw_hum  = ((uint32_t)data[1] << 12) |
                        ((uint32_t)data[2] << 4)  |
                        ((data[3] & 0xF0) >> 4);

    uint32_t raw_temp = ((uint32_t)(data[3] & 0x0F) << 16) |
                        ((uint32_t)data[4] << 8)  |
                        data[5];

    // Convert:
    // RH%  = raw_hum  / 2^20 * 100
    // T°C  = raw_temp / 2^20 * 200 - 50
    *hum  = (uint8_t)(raw_hum  * 100UL / 1048576UL);
    *temp = (uint8_t)(raw_temp * 200UL / 1048576UL - 50);

    WICED_BT_TRACE("AHT10: T=%d H=%d\n", *temp, *hum);
    return 1;
}