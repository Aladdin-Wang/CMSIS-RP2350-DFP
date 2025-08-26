[![Version](https://img.shields.io/github/v/release/Open-CMSIS-Pack/rp2350)](https://github.com/Open-CMSIS-Pack//releases/latest)

# RP2350 Draft CMSIS Pack

This is the test repository for the **RP2350 Device Family Pack (DFP)**

## Using the development repository

This development repository can be used in a local directory and [mapped as software pack](https://github.com/Open-CMSIS-Pack/cmsis-toolbox/blob/main/docs/build-tools.md#install-a-repository) using for example `cpackget` with:

    cpackget add <path>/Keil.RP2350_DFP.pdsc

## Flash Algorithm
The flash algorithm uses files from the pico_sdk which are a copy from [Raspberry Pi pico-sdk](https://github.com/raspberrypi/pico-sdk-rp2350).

## Test Project
Folder **TestOnly** contains several uVision Blinky projects showing how to setup a project for Flash or RAM target.
Flash targets use 2 different versions of a bootmetadata block. Target XSPI_2 uses the minimum version of bootmetadata. Target XSPI uses a more complex bootmetadata which requires a dedicated linker script.

- **Blinky**<br />
  Blinks a LED. SystemClock is not configured. Device runs with default clock.
- **HelloBlinky**<br />
  Blinks a LED and outputs 'Hello World' on UART0. SystemCoreClock is configured to either 125 MHz (PLL_SYS) or 48 MHz (PLL_USB).
- **Coremark**<br />
  Coremark example, outputs result on UART0. SystemCoreClock is configured to either 125 MHz (PLL_SYS) or 48 MHz (PLL_USB).

## ULINK Debugger

### [ULINK2](https://developer.arm.com/documentation/101455/latest) - RP2350 Pico2 board

ULINK2 | Pico2 
 --- |  --- 
[20 Pin ARM connector](https://developer.arm.com/documentation/101455/latest/Hardware-Description/Target-Connectors) | 
J1 (VCC) 3.3V position | 
Pin 4 GND | Debug GND 
Pin 7 SWDIO | Debug SWDIO 
Pin 9 SWCLK | Debug SWCLK 


### [ULINKplus](https://developer.arm.com/documentation/101636/latest/) - RP2350 Pico2 board

ULINKplus | Pico2
 --- | --- 
[ULINK SWD Adapter](https://developer.arm.com/documentation/101636/latest/Debug-and-Trace/ULINK-SWD-Adapter) | 
VCC | VSYS
GND | Debug GND
SWDIO | Debug SWDIO
SWCLK | Debug SWCLK
