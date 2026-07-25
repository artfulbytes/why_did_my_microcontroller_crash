#include <stdint.h>
#include "i2c.h"
#include "display.h"
#include "accel.h"

void SystemInit(void) {}

#define BORDER 2u
#define BALL_RADIUS 4
#define LWALL ((int32_t)((BORDER + BALL_RADIUS) << 8))
#define RWALL ((int32_t)((DISP_W - 1u - BORDER - BALL_RADIUS) << 8))
#define TWALL ((int32_t)((BORDER + BALL_RADIUS) << 8))
#define BWALL ((int32_t)((DISP_H - 1u - BORDER - BALL_RADIUS) << 8))

static uint8_t framebuffer[FB_SIZE] __attribute__((section(".framebuffer")));
static uint32_t pixels_drawn = 0;

static struct ball {
    int32_t px, py, vx, vy;
} ball;

static void clear_framebuffer(void)
{
    for (uint32_t i = 0; i < sizeof(framebuffer); i++) {
        framebuffer[i] = 0u;
    }
}

static void draw_border(void)
{
    uint8_t top    = (uint8_t)((1u << BORDER) - 1u);
    uint8_t bottom = (uint8_t)(0xFFu << (8u - BORDER));

    for (uint32_t col = 0; col < DISP_W; col++) {
        uint8_t side = (col < BORDER || col >= DISP_W - BORDER) ? 0xFFu : 0u;
        framebuffer[col]               = top    | side;
        framebuffer[7u * DISP_W + col] = bottom | side;
    }
    for (uint32_t page = 1u; page < 7u; page++) {
        for (uint32_t b = 0; b < BORDER; b++) {
            framebuffer[page * DISP_W + b]               = 0xFFu;
            framebuffer[page * DISP_W + DISP_W - 1u - b] = 0xFFu;
        }
    }
}

static void count_pixel(void)
{
    pixels_drawn++;
}

static void plot_pixel(int32_t page, int32_t col, uint8_t mask)
{
    framebuffer[(uint32_t)page * DISP_W + (uint32_t)col] = mask;
    count_pixel();
}

static void draw_ball(int32_t bx, int32_t by)
{
    for (int32_t dx = -BALL_RADIUS; dx <= BALL_RADIUS; dx++) {
        int32_t col    = bx + dx;
        int32_t page_a = (by - BALL_RADIUS) >> 3;
        int32_t page_b = (by + BALL_RADIUS) >> 3;

        uint8_t mask_a = 0u, mask_b = 0u;
        for (int32_t dy = -BALL_RADIUS; dy <= BALL_RADIUS; dy++) {
            if (dx * dx + dy * dy > BALL_RADIUS * BALL_RADIUS) {
                continue;
            }
            int32_t row = by + dy;
            int32_t pg  = row >> 3;
            uint8_t bit = (uint8_t)(1u << (uint32_t)(row & 7));
            if (pg == page_a) {
                mask_a |= bit;
            }
            if (pg == page_b) {
                mask_b |= bit;
            }
        }

        plot_pixel(page_a, col, mask_a);
        if (page_b != page_a) {
            plot_pixel(page_b, col, mask_b);
        }
    }
}

static void clamp_walls(void)
{
    if (ball.px < LWALL) {
        ball.px = LWALL;
        ball.vx = -(ball.vx >> 1);
    }
    if (ball.px > RWALL) {
        ball.px = RWALL;
        ball.vx = -(ball.vx >> 1);
    }
    if (ball.py < TWALL) {
        ball.py = TWALL;
        ball.vy = -(ball.vy >> 1);
    }
    if (ball.py > BWALL) {
        ball.py = BWALL;
        ball.vy = -(ball.vy >> 1);
    }
}

static void run(void)
{
    ball.px = (int32_t)(DISP_W / 2u) << 8;
    ball.py = (int32_t)(DISP_H / 2u) << 8;
    ball.vx = 0;
    ball.vy = 0;

    for (;;) {
        int16_t ax, ay;
        accel_read(&ax, &ay);
        ball.vx -= (int32_t)ax;
        ball.vy += (int32_t)ay;
        ball.vx -= ball.vx >> 4;
        ball.vy -= ball.vy >> 4;
        ball.px += ball.vx;
        ball.py += ball.vy;

        clear_framebuffer();

        draw_border();
        draw_ball(ball.px >> 8, ball.py >> 8);
        display_show(framebuffer);

        /* Move this up to fix the bug */
        clamp_walls();
    }
}

int main(void)
{
    i2c_init();
    display_init();
    accel_init();
    clear_framebuffer();
    run();
    return 0;
}
