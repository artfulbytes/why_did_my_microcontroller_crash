CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size
STFLASH = st-flash

TARGET = crash
BUILD  = build

MCU     = -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb
CFLAGS  = $(MCU) -std=gnu11 -Wall -O0 -g -ffunction-sections -fdata-sections -Idrivers
LDFLAGS = $(MCU) -Tstm32l432kcux_flash.ld --specs=nano.specs --specs=nosys.specs \
          -Wl,--gc-sections -Wl,-Map=$(BUILD)/$(TARGET).map

SRC = main.c drivers/i2c.c drivers/display.c drivers/accel.c
# Include this to print exception information over uart
#SRC += drivers/uart.c drivers/fault.c
ASM = startup_stm32l432kcux.s
OBJ = $(addprefix $(BUILD)/, $(SRC:.c=.o) $(ASM:.s=.o))

$(BUILD)/$(TARGET).bin: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/$(TARGET).elf: $(OBJ)
	$(CC) $(LDFLAGS) $(OBJ) -o $@
	$(SIZE) $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.s
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

flash: $(BUILD)/$(TARGET).bin
	$(STFLASH) --connect-under-reset write $< 0x8000000

clean:
	rm -rf $(BUILD)

.PHONY: flash clean
