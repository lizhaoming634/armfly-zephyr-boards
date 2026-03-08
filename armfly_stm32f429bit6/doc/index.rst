.. zephyr:board:: armfly_stm32f429bit6

Overview
********

The Armfly STM32F429BIT6 board is a development board based on the
STMicroelectronics STM32F429BIT6 microcontroller in an LQFP-208 package.
It combines the STM32F429 MCU with external SDRAM, display and touch
hardware, storage devices, Ethernet, and a large number of board-level
expansion interfaces.

The current Zephyr board port provides initial support for the board. The
upstream description currently focuses on the base MCU, external SDRAM,
USART1 console, LTDC display path, GT911 touch controller, SPI NOR flash,
MicroSD socket, Ethernet MAC and PHY path, RTC, LEDs, keys, and the
board-private FMC latch GPIO outputs.

For more information about the SoC, see:

- `STM32F429 product page`_
- `STM32F429 reference manual`_

Hardware
********

The full Armfly STM32F429BIT6 board includes the following hardware:

- STM32F429BIT6 MCU in an LQFP-208 package
- ARM Cortex-M4 core with FPU
- Up to 180 MHz CPU frequency
- 2 MB internal flash
- 256 KB internal SRAM
- 8 MHz high-speed external crystal
- 32.768 kHz low-speed external crystal for RTC
- 16 MB SDRAM connected over a 32-bit FMC bus
- 128 MB NAND flash
- 8 MB SPI NOR flash
- 16 KB serial EEPROM
- MicroSD card socket
- Two CAN 2.0 interfaces using SN65HVD230 transceivers
- One RS-232 port using an SP3232 transceiver
- One RS-485 port using an SP3485 transceiver
- One USB 2.0 full-speed device interface using the on-chip USB controller
- One USB 2.0 full-speed host interface using the on-chip USB controller
- Dual Ethernet interfaces:

  - One DM9000AE controller connected on the FSMC bus
  - One interface using the STM32 internal MAC with an external PHY

- WM8978 full-duplex audio codec
- Si4704 AM/FM radio module
- MPU-6050 3-axis gyroscope
- BH1750FVI ambient light sensor
- BMP180 barometric pressure sensor
- On-board microphone, speaker, stereo headphone output, microphone input,
  and line input
- Infrared receive and transmit hardware
- 5-way joystick
- One reset button and three software-controlled keys
- Four user LEDs and one power LED
- CR1220 battery holder
- PS/2 connector for keyboard or mouse
- SWD debug interface
- USB or external 7 V to 32 V power input
- Power switch
- Expansion headers for SDIO Wi-Fi, ESP8266 UART Wi-Fi, nRF24L01, nRF905,
  camera, ADC-DAC oscilloscope, AD7606, GPS, GPRS, DS18B20, DHT11, and
  magnetometer modules
- Board dimensions of 192 mm x 140 mm
- 1.6 mm, 4-layer PCB

The Zephyr board port currently provides only initial support. Many peripherals
present on the full board are not yet modeled or validated in the upstream
board description.

Supported Features
==================

.. zephyr:board-supported-hw::

The current board definition enables or describes the following hardware blocks:

- STM32F429BIT6 SoC core support
- Internal flash, SRAM, and CCM memory
- External SDRAM on FMC
- USART1 console
- GPIO, including a board-private FMC latch GPIO controller
- GPIO LEDs
- GPIO keys and ADC keys
- I2C1 with the GT911 touch controller
- SPI3 with SPI NOR flash
- SDMMC1 for the MicroSD socket
- LTDC display controller using external SDRAM
- TIM5 PWM for LCD backlight control
- RTC using the low-speed clock source
- Ethernet MAC with MDIO and external PHY

Pin Mapping
===========

Default Zephyr peripheral mapping:

- USART1 TX/RX: PA9 / PA10
- I2C1 SCL/SDA: PB6 / PB9
- GT911 INT: PH7
- SPI3 SCK/MISO/MOSI: PB3 / PB4 / PB5
- SPI3 CS: PD13
- SDMMC1 D0-D3/CK/CMD: PC8 / PC9 / PC10 / PC11 / PC12 / PD2
- SDMMC1 card detect: PE2
- TIM5 PWM CH1: PA0
- Ethernet RMII REF_CLK/CRS_DV/TX_EN/TXD0/TXD1/RXD0/RXD1:
  PA1 / PA7 / PG11 / PG13 / PB13 / PC4 / PC5
- Ethernet MDC/MDIO: PC1 / PA2

System Clock
============

The current board configuration uses the 8 MHz high-speed external oscillator
as the PLL input and runs the system clock at 168 MHz. The low-speed external
crystal is enabled for RTC operation. A dedicated PLLSAI configuration is also
provided for the LTDC pixel clock path.

Display and Touch
=================

The board DTS enables the STM32 LTDC controller for an 800 x 480 RGB panel and
assigns the external ``SDRAM1`` memory region as the framebuffer backing
storage. The GT911 touch controller is connected on ``I2C1`` and selected as
the board touch device through ``zephyr,touch``.

The LVGL pointer pseudo-device is intentionally not part of the base board DTS.
Applications that use LVGL can provide it in an overlay when needed.

Serial Port
===========

The default Zephyr console is assigned to USART1 with 115200 8N1 settings.

Programming and Debugging
*************************

.. zephyr:board-supported-runners::

Applications for the ``armfly_stm32f429bit6`` board can be built and flashed in
the usual way. The board definition provides runner support for
STM32CubeProgrammer, OpenOCD, J-Link, and pyOCD.

Flashing
========

The default runner is `STM32CubeProgrammer`_. OpenOCD, J-Link, and pyOCD can
also be selected explicitly:

.. code-block:: console

   $ west flash --runner openocd
   $ west flash --runner jlink
   $ west flash --runner pyocd

Example build and flash command for the :zephyr:code-sample:`hello_world`
application:

.. zephyr-app-commands::
   :zephyr-app: samples/hello_world
   :board: armfly_stm32f429bit6
   :goals: build flash

Debugging
=========

Debugging can be started in the usual way:

.. zephyr-app-commands::
   :zephyr-app: samples/hello_world
   :board: armfly_stm32f429bit6
   :goals: debug

.. _STM32F429 product page:
   https://www.st.com/en/microcontrollers-microprocessors/stm32f429-439.html

.. _STM32F429 reference manual:
   https://www.st.com/resource/en/reference_manual/dm00031020.pdf

.. _STM32CubeProgrammer:
   https://www.st.com/en/development-tools/stm32cubeprog.html
