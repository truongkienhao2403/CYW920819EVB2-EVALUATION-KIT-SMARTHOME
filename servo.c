#include "sparcommon.h"
#include "wiced_hal_gpio.h"
#include "wiced_timer.h"
#include "wiced_rtos.h"
#include "wiced_bt_trace.h"
#include "servo.h"

// ── Internal state ─────────────────────────────
static wiced_timer_t servo_pwm_timer;
static wiced_timer_t servo_close_timer;
static uint32_t      servo_pulse_us  = SERVO_MIN_US;
static uint8_t       servo_phase     = 0;  // 0=HIGH phase, 1=LOW phase
static uint8_t       servo_open_flag = 0;

// ── Software PWM callback ──────────────────────
// Chạy ở 2 phase:
// Phase 0: pin HIGH, đợi pulse_us
// Phase 1: pin LOW,  đợi (20000 - pulse_us) us
static void servo_pwm_callback(TIMER_PARAM_TYPE arg)
{
    if(servo_phase == 0)
    {
        // HIGH phase — kéo dài pulse_us
        wiced_hal_gpio_set_pin_output(SERVO_PIN, GPIO_PIN_OUTPUT_HIGH);
        servo_phase = 1;
        wiced_start_timer(&servo_pwm_timer, servo_pulse_us / 1000); // ms
    }
    else
    {
        // LOW phase — kéo dài phần còn lại của 20ms
        wiced_hal_gpio_set_pin_output(SERVO_PIN, GPIO_PIN_OUTPUT_LOW);
        servo_phase = 0;
        uint32_t low_ms = SERVO_PERIOD_MS - (servo_pulse_us / 1000);
        wiced_start_timer(&servo_pwm_timer, low_ms);
    }
}

// ── Auto close callback ────────────────────────
static void servo_close_callback(TIMER_PARAM_TYPE arg)
{
    WICED_BT_TRACE("Servo: auto close\n");
    servo_close();
}

// ── Init ───────────────────────────────────────
void servo_init(void)
{
    wiced_hal_gpio_configure_pin(SERVO_PIN,
        GPIO_OUTPUT_ENABLE,
        GPIO_PIN_OUTPUT_LOW);

    // Init software PWM timer
    wiced_init_timer(&servo_pwm_timer, servo_pwm_callback, 0,
        WICED_MILLI_SECONDS_TIMER);

    // Init auto-close timer (one-shot)
    wiced_init_timer(&servo_close_timer, servo_close_callback, 0,
        WICED_SECONDS_TIMER);

    // Start ở vị trí đóng
    servo_set_angle(SERVO_POS_CLOSE);

    WICED_BT_TRACE("Servo init done, pin=%d\n", SERVO_PIN);
}

// ── Set angle ──────────────────────────────────
void servo_set_angle(uint8_t angle)
{
    if(angle > 180) angle = 180;

    // Map angle 0-180 → pulse 1000-2000 us
    servo_pulse_us = SERVO_MIN_US +
        ((uint32_t)(SERVO_MAX_US - SERVO_MIN_US) * angle / 180);

    WICED_BT_TRACE("Servo: angle=%d pulse=%d us\n", angle, servo_pulse_us);

    // Restart PWM với pulse mới
    wiced_stop_timer(&servo_pwm_timer);
    servo_phase = 0;
    wiced_start_timer(&servo_pwm_timer, 1); // kick off ngay
}

// ── Open ───────────────────────────────────────
void servo_open(void)
{
    WICED_BT_TRACE("Servo: OPEN\n");
    servo_open_flag = 1;
    servo_set_angle(SERVO_POS_OPEN);

    // Tự động đóng sau SERVO_AUTO_CLOSE_S giây
    wiced_stop_timer(&servo_close_timer);
    wiced_start_timer(&servo_close_timer, SERVO_AUTO_CLOSE_S);
}

// ── Close ──────────────────────────────────────
void servo_close(void)
{
    WICED_BT_TRACE("Servo: CLOSE\n");
    servo_open_flag = 0;
    servo_set_angle(SERVO_POS_CLOSE);

    // Dừng PWM sau 500ms để servo đến vị trí xong
    // (tiết kiệm điện, không giữ torque liên tục)
    wiced_rtos_delay_milliseconds(500, KEEP_THREAD_ACTIVE);
    wiced_stop_timer(&servo_pwm_timer);
    wiced_hal_gpio_set_pin_output(SERVO_PIN, GPIO_PIN_OUTPUT_LOW);
}

// ── Getter ─────────────────────────────────────
uint8_t servo_is_open(void)
{
    return servo_open_flag;
}