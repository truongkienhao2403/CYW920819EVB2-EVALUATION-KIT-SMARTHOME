#include "sparcommon.h"
#include "wiced_hal_gpio.h"
#include "wiced_rtos.h"
#include "wiced_bt_trace.h"
#include "buzzer.h"

// ── Init ───────────────────────────────────────
void buzzer_init(void)
{
    wiced_hal_gpio_configure_pin(BUZZER_PIN,
        GPIO_OUTPUT_ENABLE,
        GPIO_PIN_OUTPUT_HIGH); // off mặc định (active LOW)

    WICED_BT_TRACE("Buzzer init done\n");
}

// ── Low level ──────────────────────────────────
void buzzer_on(void)
{
    wiced_hal_gpio_set_pin_output(BUZZER_PIN, GPIO_PIN_OUTPUT_LOW);
}

void buzzer_off(void)
{
    wiced_hal_gpio_set_pin_output(BUZZER_PIN, GPIO_PIN_OUTPUT_HIGH);
}

// ── Generic beep ───────────────────────────────
// count    : số lần beep
// on_ms    : thời gian kêu (ms)
// off_ms   : thời gian nghỉ giữa các beep (ms)
void buzzer_beep(uint8_t count, uint16_t on_ms, uint16_t off_ms)
{
    uint8_t i;
    for(i = 0; i < count; i++)
    {
        buzzer_on();
        wiced_rtos_delay_milliseconds(on_ms, KEEP_THREAD_ACTIVE);
        buzzer_off();
        if(i < count - 1)
            wiced_rtos_delay_milliseconds(off_ms, KEEP_THREAD_ACTIVE);
    }
}

// ── RFID OK — 1 beep ngắn ──────────────────────
void buzzer_beep_rfid_ok(void)
{
    WICED_BT_TRACE("Buzzer: RFID OK\n");
    buzzer_beep(1, BUZZER_BEEP_SHORT, 0);
}

// ── RFID Denied — 3 beep ngắn nhanh ───────────
void buzzer_beep_rfid_denied(void)
{
    WICED_BT_TRACE("Buzzer: RFID DENIED\n");
    buzzer_beep(3, BUZZER_BEEP_SHORT, BUZZER_BEEP_GAP);
}

// ── Gas alert — 2 beep dài lặp lại ────────────
// Gọi hàm này mỗi giây trong gas_sensor_update
// khi gas nguy hiểm để tạo hiệu ứng lặp lại
void buzzer_beep_gas_alert(void)
{
    WICED_BT_TRACE("Buzzer: GAS ALERT\n");
    buzzer_beep(2, BUZZER_BEEP_LONG, BUZZER_BEEP_GAP);
}

// ── Stop ───────────────────────────────────────
void buzzer_stop(void)
{
    buzzer_off();
}