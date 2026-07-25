#include "i2c.h"

#define RCC_AHB2ENR   (*(volatile uint32_t *)(0x40021000u + 0x4Cu))
#define RCC_APB1ENR1  (*(volatile uint32_t *)(0x40021000u + 0x58u))

#define GPIOB_MODER   (*(volatile uint32_t *)(0x48000400u + 0x00u))
#define GPIOB_OTYPER  (*(volatile uint32_t *)(0x48000400u + 0x04u))
#define GPIOB_PUPDR   (*(volatile uint32_t *)(0x48000400u + 0x0Cu))
#define GPIOB_AFRL    (*(volatile uint32_t *)(0x48000400u + 0x20u))

#define I2C1_CR1      (*(volatile uint32_t *)(0x40005400u + 0x00u))
#define I2C1_CR2      (*(volatile uint32_t *)(0x40005400u + 0x04u))
#define I2C1_TIMINGR  (*(volatile uint32_t *)(0x40005400u + 0x10u))
#define I2C1_ISR      (*(volatile uint32_t *)(0x40005400u + 0x18u))
#define I2C1_ICR      (*(volatile uint32_t *)(0x40005400u + 0x1Cu))
#define I2C1_RXDR     (*(volatile uint32_t *)(0x40005400u + 0x24u))
#define I2C1_TXDR     (*(volatile uint32_t *)(0x40005400u + 0x28u))

void i2c_init(void)
{
    RCC_AHB2ENR  |= (1u << 1);
    RCC_APB1ENR1 |= (1u << 21);

    GPIOB_MODER  &= ~((3u << (6 * 2)) | (3u << (7 * 2)));
    GPIOB_MODER  |=  ((2u << (6 * 2)) | (2u << (7 * 2)));
    GPIOB_OTYPER |=  ((1u << 6) | (1u << 7));
    GPIOB_PUPDR  &= ~((3u << (6 * 2)) | (3u << (7 * 2)));
    GPIOB_PUPDR  |=  ((1u << (6 * 2)) | (1u << (7 * 2)));
    GPIOB_AFRL   &= ~((0xFu << (6 * 4)) | (0xFu << (7 * 4)));
    GPIOB_AFRL   |=  ((4u << (6 * 4)) | (4u << (7 * 4)));

    I2C1_CR1     &= ~(1u << 0);
    I2C1_TIMINGR  = 0x00420F13u;
    I2C1_CR1     |= (1u << 0);
}

int i2c_write(uint32_t addr, const uint8_t *data, uint32_t len)
{
    while (I2C1_ISR & (1u << 15)) { }

    I2C1_CR2 = (addr << 1)
             | (len << 16)
             | (1u << 25)
             | (1u << 13);

    for (uint32_t i = 0; i < len; i++) {
        while (!(I2C1_ISR & ((1u << 1) | (1u << 4)))) { }
        if (I2C1_ISR & (1u << 4)) {
            break;
        }
        I2C1_TXDR = data[i];
    }

    while (!(I2C1_ISR & (1u << 5))) { }
    int nacked = (I2C1_ISR & (1u << 4)) ? 1 : 0;
    I2C1_ICR = (1u << 5) | (1u << 4);
    return nacked;
}

int i2c_read_reg(uint32_t addr, uint8_t reg, uint8_t *dst, uint32_t len)
{
    while (I2C1_ISR & (1u << 15)) { }

    I2C1_CR2 = (addr << 1)
             | (1u << 16)
             | (1u << 13);
    while (!(I2C1_ISR & ((1u << 1) | (1u << 4)))) { }
    if (I2C1_ISR & (1u << 4)) {
        I2C1_CR2 |= (1u << 14);
        while (!(I2C1_ISR & (1u << 5))) { }
        I2C1_ICR = (1u << 5) | (1u << 4);
        return 1;
    }
    I2C1_TXDR = reg;
    while (!(I2C1_ISR & (1u << 6))) { }

    I2C1_CR2 = (addr << 1)
             | (len << 16)
             | (1u << 25)
             | (1u << 10)
             | (1u << 13);
    for (uint32_t i = 0; i < len; i++) {
        while (!(I2C1_ISR & (1u << 2))) { }
        dst[i] = (uint8_t)I2C1_RXDR;
    }
    while (!(I2C1_ISR & (1u << 5))) { }
    I2C1_ICR = (1u << 5);
    return 0;
}
