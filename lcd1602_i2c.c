/* lcd1602_i2c.c */

#include "lcd1602_i2c.h"

#define LCD_BACKLIGHT  0x08
#define LCD_ENABLE     0x04
#define LCD_RS         0x01

static void delay_short(void)
{
    volatile uint32_t i;
    for(i=0; i<300; i++);
}

static void lcd_write_i2c(uint8_t data)
{
    wiced_hal_i2c_write(&data, 1, LCD_I2C_ADDR);
}

static void lcd_pulse_enable(uint8_t data)
{
    lcd_write_i2c(data | LCD_ENABLE);
    delay_short();

    lcd_write_i2c(data & ~LCD_ENABLE);
    delay_short();
}

static void lcd_write4bits(uint8_t data)
{
    lcd_write_i2c(data);
    lcd_pulse_enable(data);
}

static void lcd_send(uint8_t value, uint8_t mode)
{
    uint8_t high;
    uint8_t low;

    high =
        (value & 0xF0) |
        mode |
        LCD_BACKLIGHT;

    low =
        ((value << 4) & 0xF0) |
        mode |
        LCD_BACKLIGHT;

    lcd_write4bits(high);
    lcd_write4bits(low);
}

static void lcd_command(uint8_t cmd)
{
    lcd_send(cmd, 0);
}

static void lcd_data(uint8_t data)
{
    lcd_send(data, LCD_RS);
}

void lcd_clear(void)
{
    lcd_command(0x01);

    volatile uint32_t i;
    for(i=0; i<50000; i++);
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    uint8_t addr;

    if(row == 0)
        addr = 0x80 + col;
    else
        addr = 0xC0 + col;

    lcd_command(addr);
}

void lcd_print(char *str)
{
    while(*str)
    {
        lcd_data(*str++);
    }
}

void lcd_init(void)
{
    wiced_hal_i2c_init();

    wiced_hal_i2c_select_pads(
        WICED_P06,
        WICED_P07
    );

    wiced_hal_i2c_set_speed(I2CM_SPEED_100KHZ);

    volatile uint32_t i;
    for(i=0; i<100000; i++);

    lcd_write4bits(0x30);
    lcd_write4bits(0x30);
    lcd_write4bits(0x30);
    lcd_write4bits(0x20);

    lcd_command(0x28);
    lcd_command(0x0C);
    lcd_command(0x06);
    lcd_command(0x01);

    for(i=0; i<50000; i++);
}