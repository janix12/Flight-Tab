# A használt hardver · Hardware used

## M5Stack Tab5 Kit · K145

A fejlesztéshez az akkumulátorral együtt forgalmazott K145 készletet használtuk. A kijelző 5 hüvelykes, 1280 × 720 képpontos. A firmware a 3.0 előtti ESP32-P4 változatot célozza, 16 MB flashmemóriával és 32 MB PSRAM-mal. A próbákhoz használt P4 chip revíziója 1.0. Az adatlap a panelváltozatokat, a csatlakozók lábkiosztását és a kapcsolási rajzokat is tartalmazza. [Tab5 adatlap és kapcsolási rajzok](https://docs.m5stack.com/en/core/Tab5)

The K145 kit is the battery-equipped version used for development. USB-C carries power and programming data. Its ESP32-C6 handles 2.4 GHz Wi-Fi over SDIO; the installer writes the P4 firmware. [M5Stack Tab5 Wi-Fi example](https://docs.m5stack.com/en/arduino/m5tab5/wifi) · [Factory C6 recovery guide](https://docs.m5stack.com/en/guide/tab5/c6_wifi_restore)

## A gyári akku · Included battery

A Tab5 Kit hátuljára a készletben adott **NP-F550** csúszik. Kétcellás Li-ion akkumulátor, névleges feszültsége **7,4 V**, kapacitása **2000 mAh**, energiatartalma **14,8 Wh**. Akkucseréhez kapcsold ki a tabletet, tartsd lenyomva a piros reteszt és illeszd a csomagot a sínre. A gyártó szerint az USB-C töltéshez a tabletnek bekapcsolt, inicializált állapotban kell lennie. [Gyártói specifikáció, behelyezés és töltés](https://docs.m5stack.com/en/core/Tab5) · [Tab5 Kit termékoldal](https://shop.m5stack.com/products/m5stack-tab5-iot-development-kit-esp32-p4)

The kit includes a removable **NP-F550, 2S, 7.4 V, 2000 mAh (14.8 Wh)** Li-ion battery. Switch the device off before swapping packs. Charge through USB-C with the Tab5 powered on and initialised. [Manufacturer’s battery and charging instructions](https://docs.m5stack.com/en/core/Tab5)

## M5Stack Unit ENV III · U001-C

A használt külső egység a **Unit ENV III**. Csatlakoztasd a négyeres Grove kábelt a Tab5 **Port.A** aljzatába. Indítás után a **Műszerek** lapon jelenik meg a hőmérséklet (°C), a relatív páratartalom (%) és a légnyomás (hPa). A SHT30 I²C-címe `0x44`. A firmware a QMP6988 érzékelőt `0x70` és `0x56` címen is keresi. [Gyártói adatlap és rajzok](https://docs.m5stack.com/en/unit/envIII) · [M5Stack ENV Arduino-könyvtár](https://github.com/m5stack/M5Unit-ENV)

Connect the separate ENV III to Port.A using its four-wire Grove cable. The SHT30 measures temperature and relative humidity; the QMP6988 measures atmospheric pressure. Use Instruments to read all three. For a missing reading, reseat the cable and restart the tablet so the firmware probes the sensor again. [ENV III specifications](https://docs.m5stack.com/en/unit/envIII)

![Flight Tab 1.0.0 · ENV III, SHT30 és QMP6988 a Műszerek lapon](images/instruments.png)

## Térkép és adatszolgáltatók · Map and data providers

A helyi térkép és az ENV III mérései internet nélkül is elérhetők. Az élő forgalom, időjárás és felhőből letöltött térképfrissítések hálózatot igényelnek. A térképközéppont vagy a lekért terület az adott szolgáltatóhoz kerül. Az SD-kártyás napló és a mentett Wi-Fi profilok a készüléken maradnak.

The base map and local sensor readings work offline. Traffic and weather requests send the selected centre or area to their providers. [adsb.lol](https://api.adsb.lol/docs) · [RainViewer](https://www.rainviewer.com/api/weather-maps-api.html) · [Open-Meteo](https://open-meteo.com/en/docs) · [Map data credits](../maps/README.md)
