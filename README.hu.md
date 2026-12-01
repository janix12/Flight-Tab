# Flight Tab az M5Stack Tab5-höz

[**Webes USB-telepítő**](https://janix12.github.io/Flight-Tab/) · [Letölthető kiadások](https://github.com/janix12/Flight-Tab/releases) · [English guide](README.md)

A Flight Tab az 5 hüvelykes, 1280 × 720-as érintőkijelzőn mutatja a környék repülőit, a csapadék mozgását és a hőmérsékletet. A Légtérben koppints egy repülőre az adatlapjához. A **Követés** a kiválasztott járaton tartja a térkép közepét. A bal felső menüből válthatsz a térképek, a műszerek és a beállítások között.

![A Tab5 Légtér képernyőjén 21 repülő és a Budapest közelében kiválasztott RYR47PN járat látható.](docs/images/airspace.png)

## Első indítás

1. Nyisd meg a webtelepítőt asztali Chrome-ban vagy Edge-ben, és csatlakoztasd a Tab5-öt USB-C adatkábellel. A kiadás a 3.0 előtti ESP32-P4-hez készült. A próbapadunkon v1.0 revíziójú Tab5 futott.
2. Gyári rendszerről válaszd az **Első telepítés a térképpel** módot. Ezzel felülírod a jelenlegi firmware-t. Ha a korábbi Tab5-port vagy a Flight Tab fut a készüléken, használd a **Meglévő Flight Tab frissítése** módot. Ez megtartja a mentett Wi-Fi-hálózatokat, a kalibrációt és a belső térképet.
3. Indítás után nyisd meg a **Beállítások → Rendszer → Wi-Fi név → Hálózatok keresése** menüt. Válassz egy 2,4 GHz-es hálózatot, írd be a jelszót, majd koppints a **Mentés** gombra. A mentett hálózatoknál zöld pont mutatja az aktív kapcsolatot.
4. A világtérkép már az első telepítéssel felkerül. Az élő gépadatokhoz és az időjáráshoz Wi-Fi és pontos idő kell. GPS nélkül a **Térkép / GPS** lapon állíthatod be a középpontot.

[Kézi USB-telepítés, letöltési mód és fordítás](docs/usb.md) · [Térképfájlok és adatforrások](maps/README.md)

## A használt összeállítás

| Eszköz | Hogyan használja a Flight Tab? |
|---|---|
| M5Stack Tab5 Kit (K145) | ESP32-P4, 16 MB flash, 32 MB PSRAM. A 2,4 GHz-es Wi-Fi-kapcsolatot a beépített ESP32-C6 kezeli. |
| A szetthez adott NP-F550 | Levehető, kétcellás Li-ion akku, 7,4 V, 2000 mAh, 14,8 Wh. A felső sávban látható a tápellátás állapota. |
| M5Stack Unit ENV III (U001-C) | A négyeres Grove-kábel a Tab5 **Port.A** aljzatába kerül. A **Műszerek** nézet a SHT30 hőmérséklet- és páratartalom-adatait, valamint a QMP6988 légnyomásértékét mutatja. |
| microSD | Opcionális térképmásolat és környezeti napló. Automatikus tárhelymódban a készülék az írható kártyára másolja és ellenőrzi a térképet. Bekapcsolt SD-naplózáskor a mérések a kártya gyökerébe, a korábbi verziókkal közös `flightdeck-env.csv` fájlba kerülnek. |

[Hardver, akkumulátor, érzékelő és gyártói kézikönyvek](docs/hardware.md)

![A kiadott Flight Tab a csatlakoztatott ENV III adatait mutatja. Hőmérséklet 24,5 °C, páratartalom 37%, légnyomás 1022,6 hPa.](docs/images/instruments.png)

## Érintés és kijelző

A térképet húzással mozgathatod, a **+ / −** gombokkal nagyíthatod. Az óra melletti körív az aktuális térképréteg következő frissítéséig hátralévő időt mutatja. Szövegmezőre koppintva a teljes szélességű billentyűzet jelenik meg. A magyar kiosztáson közvetlenül elérhetők az ékezetes betűk. A **123** és az **ABC** vált a számok és a betűk között.

![A teljes képernyős Kijelző lapon a fényerő, a kijelzőpihenő, a hangerő és az érintőkalibráció is elérhető.](docs/images/display.png)

Ha a koppintás következetesen mellétalál, válaszd a **Beállítások → Kijelző → Érintőkalibráció** sort. Érintsd meg a négy célkereszt közepét, majd az ötödik ellenőrzőpontot. A **Mentés** eltárolja a korrekciót. A **Gyári érték** törli a korrekciót.

![Az első kalibrációs célkereszt a Tab5 kijelzőjén.](docs/images/calibration.png)

A Flight Tab az eredeti FlightDeck Tab5-re átültetett, önálló kiadású változata. [Eredeti T-Deck projekt](https://github.com/janix12/T-Deck-FlightDeck) · [Külső komponensek licencei](licenses)
