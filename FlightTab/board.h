#pragma once
#ifndef ARDUINO_M5STACK_TAB5
#error Select the M5Stack Tab5 board for this firmware.
#endif
// Tab5 microSD socket in SPI mode.
constexpr int BOARD_SDCARD_CS = 42;
constexpr int BOARD_SPI_SCK = 43;
constexpr int BOARD_SPI_MISO = 39;
constexpr int BOARD_SPI_MOSI = 44;
