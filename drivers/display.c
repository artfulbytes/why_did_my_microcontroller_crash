#include "display.h"
#include "i2c.h"

#define OLED_ADDR 0x3Cu

static void oled_cmds(const uint8_t *cmds, uint32_t n)
{
    uint8_t buf[40];
    buf[0] = 0x00u;
    for (uint32_t i = 0; i < n; i++) {
        buf[1 + i] = cmds[i];
    }
    i2c_write(OLED_ADDR, buf, n + 1u);
}

void display_init(void)
{
    static const uint8_t init_seq[] = {
        0xAE,
        0xD5, 0x80,
        0xA8, 0x3F,
        0xD3, 0x00,
        0x40,
        0x8D, 0x14,
        0x20, 0x00,
        0xA1,
        0xC8,
        0xDA, 0x12,
        0x81, 0xCF,
        0xD9, 0xF1,
        0xDB, 0x40,
        0xA4,
        0xA6,
        0xAF,
    };
    oled_cmds(init_seq, sizeof(init_seq));
}

void display_show(const uint8_t *fb)
{
    static const uint8_t window[] = {
        0x21, 0x00, 0x7F,
        0x22, 0x00, 0x07,
    };
    oled_cmds(window, sizeof(window));

    uint8_t buf[1 + 128];
    for (uint32_t page = 0; page < 8u; page++) {
        buf[0] = 0x40u;
        for (uint32_t i = 0; i < 128u; i++) {
            buf[1 + i] = fb[page * 128u + i];
        }
        i2c_write(OLED_ADDR, buf, 129u);
    }
}
