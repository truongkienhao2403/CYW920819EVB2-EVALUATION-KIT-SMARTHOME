#include "rc522.h"
#include "wiced_hal_pspi.h"
#include "wiced_hal_gpio.h"
#include "wiced_bt_trace.h"

// ── SPI low-level ──────────────────────────────
static void cs_low(void)  { wiced_hal_gpio_set_pin_output(RC522_CS_PIN, GPIO_PIN_OUTPUT_LOW);  }
static void cs_high(void) { wiced_hal_gpio_set_pin_output(RC522_CS_PIN, GPIO_PIN_OUTPUT_HIGH); }

static void rc522_write_reg(uint8_t reg, uint8_t val)
{
    uint8_t tx[2] = { (reg << 1) & 0x7E, val };
    uint8_t rx[2] = {0};
    cs_low();
    wiced_hal_pspi_exchange_data(SPI1, 2, tx, rx);
    cs_high();
}

static uint8_t rc522_read_reg(uint8_t reg)
{
    uint8_t tx[2] = { ((reg << 1) & 0x7E) | 0x80, 0x00 };
    uint8_t rx[2] = {0};
    cs_low();
    wiced_hal_pspi_exchange_data(SPI1, 2, tx, rx);
    cs_high();
    return rx[1];
}

static void rc522_set_bit(uint8_t reg, uint8_t mask)
{
    rc522_write_reg(reg, rc522_read_reg(reg) | mask);
}

static void rc522_clear_bit(uint8_t reg, uint8_t mask)
{
    rc522_write_reg(reg, rc522_read_reg(reg) & ~mask);
}

// ── Init ───────────────────────────────────────
void rc522_init(void)
{
    // CS pin
    wiced_hal_gpio_configure_pin(RC522_CS_PIN,  GPIO_OUTPUT_ENABLE, GPIO_PIN_OUTPUT_HIGH);
    // RST pin
    wiced_hal_gpio_configure_pin(RC522_RST_PIN, GPIO_OUTPUT_ENABLE, GPIO_PIN_OUTPUT_HIGH);

    // SPI init: mode 0, 1MHz, MSB first
    wiced_hal_pspi_init(SPI1,
                        SPI_MASTER,
                        INPUT_PIN_PULL_UP,
                        SPI_CLK_POLARITY_INACTIVE_LOW,
                        SPI_CLK_PHASE_DATA_DRIVEN_ON_FIRST_CLK_EDGE,
                        SPI_LSB_FIRST,
                        SPI_SS_ACTIVE_LOW,
                        1000000 /* 1MHz */);

    // Soft reset
    rc522_write_reg(CommandReg, PCD_SoftReset);
    wiced_rtos_delay_milliseconds(50, KEEP_THREAD_ACTIVE);

    // Timer config
    rc522_write_reg(TModeReg,     0x80);
    rc522_write_reg(TPrescalerReg,0xA9);
    rc522_write_reg(TReloadRegH,  0x03);
    rc522_write_reg(TReloadRegL,  0xE8);

    rc522_write_reg(TxASKReg,  0x40);
    rc522_write_reg(ModeReg,   0x3D);

    // Bật antenna
    rc522_set_bit(TxControlReg, 0x03);

    WICED_BT_TRACE("RC522 init done\n");
}

// ── Transceive ─────────────────────────────────
static uint8_t rc522_transceive(uint8_t *tx_buf, uint8_t tx_len,
                                uint8_t *rx_buf, uint8_t *rx_len)
{
    uint8_t i, n;
    uint32_t timeout;

    rc522_write_reg(ComIEnReg,   0xF7);
    rc522_write_reg(ComIrqReg,   0x7F); // clear IRQ
    rc522_set_bit  (FIFOLevelReg,0x80); // flush FIFO
    rc522_write_reg(CommandReg,  PCD_Idle);

    for(i = 0; i < tx_len; i++)
        rc522_write_reg(FIFODataReg, tx_buf[i]);

    rc522_write_reg(CommandReg,    PCD_Transceive);
    rc522_set_bit  (BitFramingReg, 0x80); // StartSend

    timeout = 100000;
    do {
        n = rc522_read_reg(ComIrqReg);
        timeout--;
    } while(timeout && !(n & 0x01) && !(n & 0x30));

    rc522_clear_bit(BitFramingReg, 0x80);

    if(!timeout)           return RC522_TIMEOUT;
    if(n & 0x01)           return RC522_TIMEOUT;
    if(rc522_read_reg(ErrorReg) & 0x1B) return RC522_ERR;

    n = rc522_read_reg(FIFOLevelReg);
    if(rx_len) *rx_len = n;
    for(i = 0; i < n && i < 16; i++)
        rx_buf[i] = rc522_read_reg(FIFODataReg);

    return RC522_OK;
}

// ── Detect card ────────────────────────────────
uint8_t rc522_detect_card(void)
{
    uint8_t tx[1] = { PICC_REQA };
    uint8_t rx[4] = {0};
    uint8_t rx_len = 0;

    rc522_write_reg(BitFramingReg, 0x07); // 7 bit

    return (rc522_transceive(tx, 1, rx, &rx_len) == RC522_OK) ? RC522_OK : RC522_ERR;
}

// ── Get UID ────────────────────────────────────
uint8_t rc522_get_uid(uint8_t *uid, uint8_t *uid_len)
{
    uint8_t tx[2] = { PICC_ANTICOLL, 0x20 };
    uint8_t rx[5] = {0};
    uint8_t rx_len = 0;

    rc522_write_reg(BitFramingReg, 0x00);

    if(rc522_transceive(tx, 2, rx, &rx_len) != RC522_OK)
        return RC522_ERR;

    // 4 byte UID + 1 byte BCC
    memcpy(uid, rx, 4);
    *uid_len = 4;
    return RC522_OK;
}