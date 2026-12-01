import assert from "node:assert/strict";
import { readFile } from "node:fs/promises";
import { createHash } from "node:crypto";
import { flash } from "../web-installer/flash.js";

const directory = new URL("../install/1.0.0/", import.meta.url);
const manifest = JSON.parse(await readFile(new URL("manifest.json", directory)));
const originalFetch = globalThis.fetch;
globalThis.fetch = async url => new Response(await readFile(url));
const parts = manifest.parts;
const md5 = bytes => createHash("md5").update(bytes).digest("hex");
function device() {
  const writes = [];
  return {
    writes, chip: { CHIP_NAME: "ESP32-P4", getChipRevision: async () => 100 },
    main: async () => {}, IS_STUB: true,
    getSecurityInfo: async () => ({parsedFlags:{SECURE_BOOT_EN:false},flashCryptCnt:0}),
    detectFlashSize: async () => "16MB", flashMd5sum: async () => parts.partitions.md5,
    async writeFlash(options) {
      assert.equal(options.eraseAll, false);
      for (const {address,data} of options.fileArray) {
        assert.equal(md5(data), options.calculateMD5Hash(data));
        writes.push(address);
      }
    },
    after: async () => {}
  };
}
try {
  for (const [mode, expected] of [["full", [0x2000,0x8000,0x10000,0x6d0000,0xe000]], ["update",[0x10000,0xe000]]]) {
    const loader = device();
    await flash(loader, manifest, directory, mode, () => {});
    assert.deepEqual(loader.writes, expected);
  }
  for (const [change, error] of [
    [d => {d.chip.CHIP_NAME = "ESP32-S3";}, /chip/],
    [d => {d.chip.getChipRevision = async () => 300;}, /revision/],
    [d => {d.detectFlashSize = async () => "8MB";}, /size/],
    [d => {d.secureDownloadMode = true;}, /security/],
    [d => {d.flashMd5sum = async () => "unknown";}, /layout/]
  ]) {
    const loader = device(); change(loader);
    await assert.rejects(flash(loader, manifest, directory, "update", () => {}), error);
    assert.deepEqual(loader.writes, []);
  }
  const bad = structuredClone(manifest);
  bad.parts.app.sha256 = "0".repeat(64);
  const loader = device();
  await assert.rejects(flash(loader, bad, directory, "update", () => {}), /digest/);
  assert.deepEqual(loader.writes, []);
  console.log("OK: full, update, chip, revision, flash size, security, layout, SHA-256");
} finally {
  globalThis.fetch = originalFetch;
}
