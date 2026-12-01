import { flash } from "./flash.js";
import { ESPLoader, Transport } from "./vendor/esptool-js-0.7.1.js";

const hu = document.documentElement.lang === "hu";
const text = (h, e) => hu ? h : e;
const messages = {
  download: text("Kiadási fájlok letöltése és SHA-256 ellenőrzése…", "Downloading files and checking SHA-256…"),
  check: text("Chiprevízió, flashméret és védelem ellenőrzése…", "Checking chip revision, flash size and protection…"),
  writing: text("Írás és visszaellenőrzés. Hagyd csatlakoztatva a tabletet.", "Writing and verifying. Keep the tablet connected."),
  done: text("Telepítés ellenőrizve. A Tab5 újraindul.", "Installation verified. The Tab5 is restarting."),
  restart: text("Telepítés ellenőrizve. Indítsd újra a Tab5-öt.", "Installation verified. Restart the Tab5."),
  chip: text("Ehhez a kiadáshoz ESP32-P4 szükséges.", "This release requires ESP32-P4."),
  revision: text("A támogatott ESP32-P4 chiprevízió 3.0 alatti.", "This release requires an ESP32-P4 revision below 3.0."),
  security: text("Az eszköz flashvédelme vagy betöltője nem kompatibilis.", "Incompatible flash security or bootloader."),
  size: text("A firmware 16 MB flashmemóriát igényel.", "This firmware requires 16 MB flash."),
  layout: text("Eltérő partíciókiosztás. Ha le szeretnéd cserélni a jelenlegi rendszert, válaszd az első telepítést.", "Different partition layout. Choose first installation if you intend to replace the current system."),
  digest: text("A letöltött fájl ellenőrzőösszege eltér. Töltsd újra az oldalt.", "Downloaded file failed verification. Reload the page."),
  manifest: text("Hibás kiadásleíró.", "Invalid release manifest."),
  downloadFail: text("A kiadás letöltése sikertelen.", "Could not download the release.")
};
const el = id => document.getElementById(id);
function report(key, percent) {
  el("status").textContent = messages[key];
  el("progress").hidden = !["writing","done","restart"].includes(key);
  el("progress").value = percent;
}
function help() {
  el("mode-help").textContent = el("mode").value === "update"
    ? text("A frissítés megtartja a mentett hálózatokat, a kalibrációt és a térképet.", "Update keeps saved networks, calibration and map.")
    : text("A teljes telepítés lecseréli a jelenlegi firmware-t, a partíciókiosztást és a belső világtérképet. A korábbi rendszer adatai elveszhetnek.", "First installation replaces the firmware, partition table and internal map. Existing system data may be lost.");
}
async function json(url) {
  const response = await fetch(url, {cache:"no-cache"});
  if (!response.ok) throw Error("downloadFail");
  return response.json();
}
function guard(event) { event.preventDefault(); event.returnValue = ""; }

el("mode").addEventListener("change", help);
help();
try {
  const versions = await json(new URL("../install/versions.json", import.meta.url));
  if (!versions.length || !versions.every(v => /^\d+\.\d+\.\d+$/.test(v))) throw Error("manifest");
  for (const version of versions) el("version").add(new Option(version, version));
  if (navigator.serial?.requestPort && window.isSecureContext) el("controls").disabled = false;
  else el("status").textContent = text("USB-telepítéshez nyisd meg ezt az oldalt asztali Chrome-ban vagy Edge-ben.", "Open this page in desktop Chrome or Edge for USB installation.");
} catch {
  el("status").textContent = messages.downloadFail;
}

el("install").addEventListener("click", async () => {
  el("controls").disabled = true;
  el("progress").hidden = true;
  el("status").textContent = text("Válaszd ki a Tab5 USB-portját.", "Select the Tab5 USB port.");
  window.addEventListener("beforeunload", guard);
  let transport;
  try {
    const port = await navigator.serial.requestPort({filters:[{usbVendorId:0x303a, usbProductId:0x1001}]});
    const version = el("version").value;
    const directory = new URL("../install/" + version + "/", import.meta.url);
    const manifest = await json(new URL("manifest.json", directory));
    if (manifest.version !== version) throw Error("manifest");
    transport = new Transport(port, false);
    const terminal = { clean() {}, write() {}, writeLine() {} };
    const loader = new ESPLoader({transport, terminal, baudrate:460800, romBaudrate:115200});
    await flash(loader, manifest, directory, el("mode").value, report);
  } catch (error) {
    el("progress").hidden = true;
    el("status").textContent = error.name === "NotFoundError" ? text("Portválasztás megszakítva.", "Port selection cancelled.")
      : messages[error.message] || text("Sikertelen telepítés. Nézd meg az USB-hibaelhárítást.", "Installation failed. See USB troubleshooting.") + " " + error.message;
  } finally {
    try { await transport?.disconnect(); } catch { /* The device may have rebooted. */ }
    window.removeEventListener("beforeunload", guard);
    el("controls").disabled = false;
  }
});
