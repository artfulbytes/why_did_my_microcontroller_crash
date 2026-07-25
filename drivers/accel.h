#pragma once
#include <stdint.h>

void accel_init(void);
void accel_read(int16_t *ax, int16_t *ay);
