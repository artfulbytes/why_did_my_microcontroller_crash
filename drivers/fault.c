#include "fault.h"
#include "uart.h"
#include <stdint.h>

#define CFSR      (*(volatile uint32_t *)0xE000ED28u)
#define HFSR      (*(volatile uint32_t *)0xE000ED2Cu)
#define BFAR      (*(volatile uint32_t *)0xE000ED38u)
#define DHCSR     (*(volatile uint32_t *)0xE000EDF0u)

void hard_fault_c(uint32_t *frame)
{
    uart_init();
    uart_puts("\033[1;31m\r\n*** HardFault ***\r\n\033[31m");

    uart_puts("R0  = "); uart_put_hex32(frame[0]); uart_puts("\r\n");
    uart_puts("R1  = "); uart_put_hex32(frame[1]); uart_puts("\r\n");
    uart_puts("R2  = "); uart_put_hex32(frame[2]); uart_puts("\r\n");
    uart_puts("R3  = "); uart_put_hex32(frame[3]); uart_puts("\r\n");
    uart_puts("R12 = "); uart_put_hex32(frame[4]); uart_puts("\r\n");
    uart_puts("LR  = "); uart_put_hex32(frame[5]); uart_puts("\r\n");
    uart_puts("PC  = "); uart_put_hex32(frame[6]); uart_puts("\r\n");
    uart_puts("xPSR= "); uart_put_hex32(frame[7]); uart_puts("\r\n");

    uint32_t cfsr = CFSR;
    uart_puts("\r\nCFSR= "); uart_put_hex32(cfsr);
    if (cfsr & (1u << 10)) {
        uart_puts(" IMPRECISERR");
    }
    if (cfsr & (1u << 9)) {
        uart_puts(" PRECISERR");
    }
    if (cfsr & (1u << 15)) {
        uart_puts(" BFARVALID");
    }
    // ... STKERR, UNSTKERR, IBUSERR, UFSR flags etc.
    uart_puts("\r\nHFSR= "); uart_put_hex32(HFSR); uart_puts("\r\n");
    if (cfsr & (1u << 15)) {
        uart_puts("BFAR= "); uart_put_hex32(BFAR); uart_puts("\r\n");
    }

    uart_puts("\r\nStack @ "); uart_put_hex32((uint32_t)frame); uart_puts(":\r\n");
    for (int i = 0; i < 16; i++) {
        uart_puts("  ");
        uart_put_hex32((uint32_t)(frame + i));
        uart_puts(": ");
        uart_put_hex32(frame[i]);
        uart_puts("\r\n");
    }

    uart_puts("\033[0m");

    uart_drain();

    if (DHCSR & 1u) {
        __asm volatile("bkpt #0");
    }
    while (1) { }
}

// naked: prevents compiler from adjusting SP before we read it
__attribute__((naked)) void HardFault_Handler(void)
{
    __asm volatile (
        "mrs r0, msp     \n"
        "b hard_fault_c  \n"
    );
}
