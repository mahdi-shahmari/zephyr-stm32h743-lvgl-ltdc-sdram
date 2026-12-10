# Zephyr + LVGL on STM32H743: LTDC display, SDRAM framebuffer, polled touch

A Zephyr RTOS (v4.0.0) demo on a custom STM32H743 board. It drives a 7" 800x480
RGB panel through LTDC from an external SDRAM framebuffer, runs an LVGL 8 UI, and
reads an XPT2046 touch controller over bit-banged SPI.

![demo](docs/demo.jpg)

## Features

- Custom board definition (`boards/custom/my_h743_board`), 480 MHz core clock
- 32 MB SDRAM (MT48LC16M16A2) on FMC, used as the LTDC framebuffer
- LTDC RGB565 output, 800x480, about 54 Hz
- LVGL 8 UI with a card menu, a System info page, an About page and an icon viewer
- Software 180 degree rotation (the board is mounted upside down)
- XPT2046 touch, polled over software SPI, with press and release debouncing

## Hardware

| Part | Details |
|---|---|
| MCU | STM32H743, 25 MHz HSE, PLL1 480 MHz, PLL3R 30 MHz pixel clock |
| SDRAM | MT48LC16M16A2, 32 MB, 16-bit, SDCLK 120 MHz |
| Display | AT070TN94, 7", 800x480, RGB565 over LTDC |
| Touch | XPT2046 on software SPI |
| Debug | USART1 115200 8N1, LED0 PB0, LED1 PB1 |

## Pinout

| Function | Pins |
|---|---|
| LTDC sync and clock | CLK PG7, DE PF10, HSYNC PI10, VSYNC PI9 |
| LTDC red R3-R7 | PH9, PH10, PH11, PH12, PG6 |
| LTDC green G2-G7 | PH13, PH14, PH15, PI0, PI1, PI2 |
| LTDC blue B3-B7 | PG11, PI4, PI5, PI6, PI7 |
| Backlight | PB5 (active high) |
| FMC data D0-D15 | PD14, PD15, PD0, PD1, PE7-PE15, PD8, PD9, PD10 |
| FMC address A0-A12 | PF0-PF5, PF12-PF15, PG0, PG1, PG2 |
| FMC bank BA0, BA1 | PG4, PG5 |
| FMC control | SDCLK PG8, SDNWE PC0, SDNE0 PC2_C, SDCKE0 PC3_C, SDNRAS PF11, SDNCAS PG15, NBL0 PE0, NBL1 PE1 |
| Touch (software SPI) | CLK PH6, MOSI PI3, MISO PG3, CS PI8 (PEN PH7 not used) |

## Build and flash

Requirements: a Zephyr v4.0.0 workspace with the toolchain installed, and OpenOCD.

```
west build -b my_h743_board .
west flash --runner openocd
```

The board definition lives in this repository. `CMakeLists.txt` adds it with
`BOARD_ROOT`, so the Zephyr tree is not modified.

## Engineering notes

Problems found during bring-up and how they were solved:

- **SDRAM:** a walking-bit and address-line test passes with 0 errors at 120 MHz
  (13 row, 9 column bits, 4 banks, CAS 3).
- **Random white jumps on the panel:** traced to the pixel clock. Moving it from
  32 MHz to 30 MHz made the picture stable.
- **Touch release:** the XPT2046 pen interrupt pin was unreliable on this board, so
  touch is read by polling the controller pressure. A worst-case read takes
  362 us idle and 1081 us when touched, called every 30 ms by LVGL.
- **DMA2D and D-cache:** enabling LVGL DMA2D showed horizontal artifacts until cache
  maintenance was enabled. Measured full-screen refresh was 87.5 ms with DMA2D
  and 104.4 ms without. DMA2D is left off (the UI is already smooth) but the
  option is documented in `prj.conf`.
- **Stack:** LVGL needs a bigger main thread stack here (`CONFIG_MAIN_STACK_SIZE=8192`).

## Project structure

```
boards/custom/my_h743_board/   board definition (devicetree, Kconfig)
src/main.c                     init, rotation, touch driver
src/menu.c                     card menu
src/sysinfo.c                  System info page
src/about.c                    About page with QR codes
src/icons.c                    LVGL symbol viewer
prj.conf                       Zephyr and LVGL configuration
```

## Planned

- Handwriting recognition with TensorFlow Lite Micro
- Voice command recognition with an I2S MEMS microphone

## License

MIT, see `LICENSE`.