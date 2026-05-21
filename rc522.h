#ifndef RC522_H
#define RC522_H

#include "wiced_hal_gpio.h"
#include "wiced_hal_pspi.h"

// Pins
#define RC522_CS_PIN    WICED_P11
#define RC522_RST_PIN   WICED_P17

// RC522 Registers
#define CommandReg      0x01
#define ComIEnReg       0x02
#define ComIrqReg       0x04
#define ErrorReg        0x06
#define FIFODataReg     0x09
#define FIFOLevelReg    0x0A
#define ControlReg      0x0C
#define BitFramingReg   0x0D
#define ModeReg         0x11
#define TxControlReg    0x14
#define TxASKReg        0x15
#define CRCResultRegH   0x21
#define CRCResultRegL   0x22
#define TModeReg        0x2A
#define TPrescalerReg   0x2B
#define TReloadRegH     0x2C
#define TReloadRegL     0x2D

// Commands
#define PCD_Idle        0x00
#define PCD_CalcCRC     0x03
#define PCD_Transceive  0x0C
#define PCD_SoftReset   0x0F

// MIFARE
#define PICC_REQA       0x26
#define PICC_ANTICOLL   0x93

#define RC522_OK        0
#define RC522_ERR       1
#define RC522_TIMEOUT   2

void     rc522_init(void);
uint8_t  rc522_detect_card(void);
uint8_t  rc522_get_uid(uint8_t *uid, uint8_t *uid_len);

#endif