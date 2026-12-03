#ifndef I2C_H
#define I2C_H
#include<lpc17xx.h>
#include<stdint.h>

#define I2C0 LPC_I2C0
#define SDA0 (1 << 22)
#define SCL0 (1 << 24)
#define CLL 5
#define CLH 5
#define I2C0_EN (1 << 6)
#define I2C0_Start_Bit (1 << 5)
#define I2C0_INTR (1 << 3)
#define I2C0_Stop_Bit (1 << 4)
#define AA (1 << 2)

typedef enum
{
    start_sent = 0x08,
    rep_start_sent = 0x10,
    address_write_sent = 0x18,
    data_sent = 0x28,
    address_read_sent = 0x40,
    data_read = 0x50,
    data_read_NACK = 0x58
} i2c_status_code;


void I2C_init(void);
uint8_t I2C_start(void);
void I2C_stop(void);
uint8_t I2C_read(uint8_t, uint8_t*);
uint8_t I2C_write(uint8_t);
uint8_t I2C_read_reg(uint8_t, uint8_t, uint8_t*)
#endif
