#pragma once
#include <stdint.h>

void i2c_init(void);
int i2c_write(uint32_t addr, const uint8_t *data, uint32_t len);
int i2c_read_reg(uint32_t addr, uint8_t reg, uint8_t *dst, uint32_t len);
