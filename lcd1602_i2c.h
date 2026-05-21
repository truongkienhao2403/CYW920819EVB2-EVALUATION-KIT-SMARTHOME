/* lcd1602_i2c.h */

#ifndef LCD1602_I2C_H
#define LCD1602_I2C_H

#include "wiced_hal_i2c.h"
#include "wiced_hal_gpio.h"

#define LCD_I2C_ADDR   0x27

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_print(char *str);

#endif