# why_did_my_microcontroller_crash
Demo code used in the video. The code is illustrative and not production grade.

![assembly](images/assembly.png)

Built and tested on the following parts:

- **NUCLEO-L432KC** (STM32L432KC, Cortex-M4)
- [128x64px OLED I2C display with SSD1306](https://joy-it.net/en/products/SBC-OLED01V2)
- Accelerometer ADXL345

## Build & flash

Requires `arm-none-eabi-gcc` and `st-flash` (from [stlink-tools](https://github.com/stlink-org/stlink)) on `PATH`.

```sh
make
make flash
make clean
```

## Debugging in VS code
Requires the cortex-debug extension. See [`.vscode/launch.json`](.vscode/launch.json) for the configuration.

### SVD
In the video, I used the [cortex-m4-scb.svd file from Memfault](https://github.com/memfault/interrupt/blob/master/example/cortex-m-fault-debug/cortex-m4-scb.svd).
