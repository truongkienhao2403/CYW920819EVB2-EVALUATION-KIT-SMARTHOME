#ifndef _SERVO_H_
#define _SERVO_H_

#include "sparcommon.h"
#include "wiced_timer.h"

// ── Pin ────────────────────────────────────────
#define SERVO_PIN           WICED_P13   // đổi pin tại đây

// ── Servo timing (microseconds) ────────────────
#define SERVO_MIN_US        1000    // 1ms  = 0°
#define SERVO_MAX_US        2000    // 2ms  = 180°
#define SERVO_PERIOD_MS     20      // 50Hz = 20ms period

// ── Positions ──────────────────────────────────
#define SERVO_POS_CLOSE     0       // degrees — cửa đóng
#define SERVO_POS_OPEN      90      // degrees — cửa mở

// ── Auto close delay ───────────────────────────
#define SERVO_AUTO_CLOSE_S  5       // giây tự động đóng sau khi mở

// ── API ────────────────────────────────────────
void servo_init(void);
void servo_set_angle(uint8_t angle);  // 0-180 degrees
void servo_open(void);
void servo_close(void);
uint8_t servo_is_open(void);

#endif // _SERVO_H_