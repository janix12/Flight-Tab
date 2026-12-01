# USB-telepítés és fordítás · USB installation and build

[Magyar webtelepítő](https://janix12.github.io/Flight-Tab/) · [English web installer](https://janix12.github.io/Flight-Tab/en.html) · [Release ZIP](https://github.com/janix12/Flight-Tab/releases/latest)

## Telepítés és helyreállítás

A webtelepítőhöz asztali Chrome vagy Edge és USB-C adatkábel szükséges. A **Frissítés** mód a partíciótábla ellenőrzése után az alkalmazást és az app0 indításválasztóját írja. A mentett profilokat, a kalibrációt és a belső világtérképet megtartja. Az **Első telepítés** a rendszerbetöltőt, a partíciótáblát és a térképet is lecseréli. Idegen firmware adatai elveszhetnek. A webtelepítő írás előtt ellenőrzi a letöltések SHA-256 összegét, a chipet, a chiprevíziót, a flashméretet és a védelmet. Írás után az eszközön ellenőrzi az egyes fájlokat.

Ha a Tab5 nem jelenik meg, zárd be a soros monitort. Csatlakoztatott adatkábellel tartsd nyomva a Tab5 bekapcsológombját, amíg a zöld LED villogni kezd, majd engedd fel. Válaszd ki újra a portot. Megszakadt írás után ugyanígy lépj letöltési módba és ismételd meg a telepítést. [M5Stack letöltési mód](https://docs.m5stack.com/en/core/Tab5)

## Manual installation · Kézi telepítés

Download and extract `FlightTab-1.0.0-USB.zip` from Releases. Install Espressif esptool 5 and run these commands in the extracted folder. Substitute your own port for `COM9`. Verify that the reported chip is **ESP32-P4, revision below v3.0**, with **16 MB flash** before writing. Use the web installer for automatic compatibility checks. A ZIP kibontott mappájában futtasd a parancsokat. Írás előtt ellenőrizd a chipet, revíziót és flashméretet. [Espressif esptool documentation](https://docs.espressif.com/projects/esptool/en/latest/esp32p4/)

```powershell
py -m pip install esptool==5.1.0
py -m esptool --chip esp32p4 --port COM9 flash-id
```

**First installation / Első telepítés** replaces the existing system. The complete package includes the offline map.

```powershell
py -m esptool --chip esp32p4 --port COM9 write-flash 0x2000 FlightTab-bootloader.bin 0x8000 FlightTab-partitions.bin 0x10000 FlightTab-app.bin 0x6d0000 WORLD.FDM 0xe000 FlightTab-boot_app0.bin
```

**Update / Frissítés** for an existing compatible Flight Tab installation. The first command must succeed before running the second.

```powershell
py -m esptool --chip esp32p4 --port COM9 verify-flash 0x8000 FlightTab-partitions.bin
py -m esptool --chip esp32p4 --port COM9 write-flash 0x10000 FlightTab-app.bin 0xe000 FlightTab-boot_app0.bin
```

If the port is missing or busy, close other serial applications, use a data cable and hold the power button until the green LED blinks. Release the button, select the port and retry. The in-app firmware menu shows the running version. [M5Stack download mode](https://docs.m5stack.com/en/core/Tab5)

## Fordítás · Build from source

Windows PowerShell, internet az első beállításhoz. A projekt gyökeréből futtasd az alábbiakat. A script rögzíti az Arduino ESP32 core (3.3.7), a Tab5 függőségek és a `prev3` cél beállításait. A binárisok a `firmware/` könyvtárba kerülnek. A csomagoló Python 3-at használ.

Run from the repository root in Windows PowerShell. Setup downloads the pinned tools and libraries and performs a build. On later builds, omit `-Setup`. To create the offline ZIP and versioned web manifest, run the final command.

```powershell
.\build.ps1 -Setup
.\build.ps1
py tools/package_release.py
```

To publish a new version, set `FW_VERSION` in `FlightTab/firmware_version.h`, build and package it, commit the version directory and catalog, then attach the generated USB ZIP to the matching GitHub Release. Pages serves the installer from the repository root on `main`. Keep previous version directories intact for USB rollback.
