# Flight Tab for M5Stack Tab5

[**USB web installer**](https://janix12.github.io/Flight-Tab/en.html) · [Firmware releases](https://github.com/janix12/Flight-Tab/releases) · [Magyar képes útmutató](README.hu.md)

Explore aircraft, rain radar and regional temperatures on the Tab5’s 1280 × 720 touchscreen. Tap an aircraft for its flight card or follow it on the moving map. The top-left menu opens Airspace, weather layers, Instruments and Settings. The ring beside the clock counts down to the next data refresh.

![Flight Tab Airspace with 21 aircraft and a selected flight near Budapest.](docs/images/airspace.png)

## Getting started

1. Connect the Tab5 with a USB-C data cable and open the web installer in desktop Chrome or Edge. This release targets ESP32-P4 revisions before 3.0 with 16 MB flash. The development unit is revision 1.0.
2. Choose **First installation with map** to replace the factory software and install the offline world map. Choose **Update an existing Flight Tab** when upgrading the earlier Tab5 port or Flight Tab using the same partition layout. Update preserves networks, calibration and map storage.
3. In **Settings → System → Wi-Fi name**, scan for a 2.4 GHz network and save its password. A green dot marks the connected network. Live flight and weather data use Wi-Fi and a synchronised clock. Set a manual centre in **Map / GPS** if you have no GPS fix.
4. Drag to pan, use **+ / −** to zoom, or open Instruments for local measurements. Tap a text field for the on-screen keyboard. **123** and **ABC** switch between numbers and letters.

[Manual USB install, recovery and building](docs/usb.md) · [Map data and attribution](maps/README.md)

## Hardware used

| Part | Function |
|---|---|
| M5Stack Tab5 Kit (K145) | ESP32-P4, 16 MB flash, 32 MB PSRAM and an ESP32-C6 for 2.4 GHz Wi-Fi. |
| Included NP-F550 | Removable 2S Li-ion battery, 7.4 V, 2000 mAh, 14.8 Wh. The top bar shows power status. |
| M5Stack Unit ENV III (U001-C) | Connect its Grove cable to **Port.A**. Instruments displays temperature and humidity from the SHT30 and atmospheric pressure from the QMP6988. |
| Optional microSD | Automatic storage copies and verifies the map on a writable card. Enable SD logging to append local measurements to `/flightdeck-env.csv`, compatible with the earlier Tab5 port. |

[Hardware references, battery and sensor documentation](docs/hardware.md)

![Flight Tab 1.0.0 on the development unit showing 24.5 °C, 37% humidity and 1022.6 hPa from the ENV III.](docs/images/instruments.png)

## Display and touch

Open **Settings → Display** to set brightness, volume, screen timeout, theme and language. For a consistent touch offset, open calibration, tap the four targets and then the verification point. Save to apply the correction after reboot. Use the factory option to clear it.

| Display settings | First calibration target |
|---|---|
| ![Display settings on the Tab5](docs/images/display.png) | ![First touch calibration target](docs/images/calibration.png) |

Flight Tab is derived from FlightDeck for the LilyGO T-Deck and has its own Tab5 firmware releases and installer. [Upstream project](https://github.com/janix12/T-Deck-FlightDeck) · [Third-party notices](licenses)
