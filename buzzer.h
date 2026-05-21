#ifndef _BUZZER_H_
#define _BUZZER_H_

#include "sparcommon.h"

// ── Pin ────────────────────────────────────────
#define BUZZER_PIN      WICED_P11   // đổi pin tại đây

// ── Beep patterns ──────────────────────────────
#define BUZZER_BEEP_SHORT   100     // ms
#define BUZZER_BEEP_LONG    500     // ms
#define BUZZER_BEEP_GAP     100     // ms giữa các beep

// ── API ────────────────────────────────────────
void buzzer_init(void);
void buzzer_on(void);
void buzzer_off(void);
void buzzer_beep(uint8_t count, uint16_t on_ms, uint16_t off_ms);
void buzzer_beep_rfid_ok(void);      // 1 beep ngắn — quét thẻ OK
void buzzer_beep_rfid_denied(void);  // 3 beep ngắn — thẻ không hợp lệ
void buzzer_beep_gas_alert(void);    // beep dài liên tục — gas nguy hiểm
void buzzer_stop(void);

#endif // _BUZZER_H_