#pragma once
#include <stdint.h>

#define DISP_W 128u
#define DISP_H 64u
#define FB_SIZE (DISP_W * DISP_H / 8u)

void display_init(void);
void display_show(const uint8_t *fb);
