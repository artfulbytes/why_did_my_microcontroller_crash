#include "accel.h"
#include "i2c.h"

#define ADXL_ADDR 0x53u

void accel_init(void)
{
    uint8_t fmt[2] = { 0x31u, 0x0Bu };
    i2c_write(ADXL_ADDR, fmt, 2u);
    uint8_t pwr[2] = { 0x2Du, 0x08u };
    i2c_write(ADXL_ADDR, pwr, 2u);
}

void accel_read(int16_t *ax, int16_t *ay)
{
    uint8_t raw[4];
    i2c_read_reg(ADXL_ADDR, 0x32u, raw, 4u);
    *ax = (int16_t)((raw[1] << 8) | raw[0]);
    *ay = (int16_t)((raw[3] << 8) | raw[2]);
}
