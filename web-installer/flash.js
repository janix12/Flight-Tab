const offsets = {bootloader: 0x2000, partitions: 0x8000, app: 0x10000, world: 0x6d0000, boot_app0: 0xe000};

export async function flash(loader, manifest, directory, mode, report) {
  if (manifest.chip !== "ESP32-P4" || !["full", "update"].includes(mode)) throw Error("manifest");
  const names = mode === "full" ? Object.keys(offsets) : ["app", "boot_app0"];
  const files = [];
  report("download", 0);
  for (const name of names) {
    const record = manifest.parts[name];
    if (record.address !== offsets[name] || !/^[\w.-]+$/.test(record.file)) throw Error("manifest");
    const response = await fetch(new URL(record.file, directory));
    if (!response.ok) throw Error("downloadFail");
    const data = new Uint8Array(await response.arrayBuffer());
    const digest = new Uint8Array(await crypto.subtle.digest("SHA-256", data));
    const hash = Array.from(digest, byte => byte.toString(16).padStart(2, "0")).join("");
    if (data.length !== record.size || hash !== record.sha256) throw Error("digest");
    files.push({record, data});
  }
  report("check", 0);
  await loader.main();
  if (loader.chip.CHIP_NAME !== "ESP32-P4") throw Error("chip");
  const revision = await loader.chip.getChipRevision(loader);
  if (!Number.isInteger(revision) || revision < 0 || revision >= 300) throw Error("revision");
  if (loader.secureDownloadMode || !loader.IS_STUB) throw Error("security");
  const security = await loader.getSecurityInfo();
  if (security.parsedFlags.SECURE_BOOT_EN || security.flashCryptCnt !== 0) throw Error("security");
  if (await loader.detectFlashSize() !== "16MB") throw Error("size");
  const layout = manifest.parts.partitions;
  if (mode === "update" && await loader.flashMd5sum(offsets.partitions, layout.size) !== layout.md5) throw Error("layout");
  const total = files.reduce((sum, part) => sum + part.data.length, 0);
  let done = 0;
  for (const {record, data} of files) {
    await loader.writeFlash({
      fileArray: [{address: record.address, data}],
      flashSize: "keep", flashMode: "keep", flashFreq: "keep", compress: true, eraseAll: false,
      calculateMD5Hash: () => record.md5,
      reportProgress: (_i, sent, size) => report("writing", Math.floor(100 * (done + data.length * sent / size) / total))
    });
    done += data.length;
  }
  try {
    await loader.after("custom_reset", false, "D0|R1|W200|R0|W200");
    report("done", 100);
  } catch {
    report("restart", 100);
  }
}
