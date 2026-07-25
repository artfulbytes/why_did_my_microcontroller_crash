#pragma once
// Link fault.c to replace the weak HardFault_Handler alias with a real dump
// over USART2 (ST-Link VCP, PA2, 115200 baud). Build with WITH_HARDFAULT=1.
// The default demo build deliberately leaves HardFault_Handler weak so the
// fault lands in Default_Handler — that confusion is part of the walkthrough.
