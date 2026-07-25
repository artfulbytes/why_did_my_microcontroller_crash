#include "uart.h"
#include <stdint.h>

// USART2 TX = PA2, AF7, ST-Link VCP bridge (SB2 default).
// All init assumes the default 4 MHz MSI clock (SystemInit is empty).

#define RCC_AHB2ENR   (*(volatile uint32_t *)0x4002104Cu)
#define RCC_APB1ENR1  (*(volatile uint32_t *)0x40021058u)

#define GPIOA_MODER   (*(volatile uint32_t *)0x48000000u)
#define GPIOA_OSPEEDR (*(volatile uint32_t *)0x48000008u)
#define GPIOA_AFRL    (*(volatile uint32_t *)0x48000020u)

#define USART2_CR1    (*(volatile uint32_t *)0x40004400u)
#define USART2_BRR    (*(volatile uint32_t *)0x4000440Cu)
#define USART2_ISR    (*(volatile uint32_t *)0x4000441Cu)
#define USART2_TDR    (*(volatile uint32_t *)0x40004428u)

void uart_init(void)
{
    RCC_AHB2ENR  |= (1u << 0);    // GPIOAEN
    RCC_APB1ENR1 |= (1u << 17);   // USART2EN

    // PA2 → AF mode, high speed, AF7 (USART2_TX)
    GPIOA_MODER   &= ~(3u << (2u * 2u));
    GPIOA_MODER   |=  (2u << (2u * 2u));
    GPIOA_OSPEEDR &= ~(3u << (2u * 2u));
    GPIOA_OSPEEDR |=  (3u << (2u * 2u));
    GPIOA_AFRL    &= ~(0xFu << (2u * 4u));
    GPIOA_AFRL    |=  (7u  << (2u * 4u));

    USART2_CR1 = 0;
    // 4 MHz / 115200 = 34.72 → 35; actual 114286 bps, 0.79% error
    USART2_BRR = 35u;
    USART2_CR1 = (1u << 3)   // TE
               | (1u << 0);  // UE
}

void uart_putc(char c)
{
    while (!(USART2_ISR & (1u << 7))) { }  // wait TXE
    USART2_TDR = (uint32_t)(uint8_t)c;
}

void uart_puts(const char *s)
{
    while (*s) {
        uart_putc(*s++);
    }
}

void uart_drain(void)
{
    while (!(USART2_ISR & (1u << 6))) { }  // wait for last byte to finish transmitting
}

void uart_put_hex32(uint32_t v)
{
    uart_puts("0x");
    for (int i = 28; i >= 0; i -= 4) {
        uint32_t nibble = (v >> (uint32_t)i) & 0xFu;
        uart_putc(nibble < 10u ? '0' + (char)nibble : 'a' + (char)(nibble - 10u));
    }
}
