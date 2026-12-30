/* SPDX-License-Identifier: GPL-3.0-only -- Amalthea installer (docs/install.html)
 *
 * Installs, updates or removes Amalthea from Chrome or Edge over WebUSB ADB (Tango / ya-webadb, vendored in
 * js/vendor/webadb.js). Everything that changes the Brick is done by the device-side script shipped in the
 * release (payload/amalthea-device.sh). The Brick's old adbd has no exit codes and no exec: service, so every
 * command goes through "shell:" and its result is read from the RESULT= line the script prints.
 *
 * The page shows phases, one progress bar and one line of status; every detail goes to the log (Show log).
 *
 * Test hooks (used by installer/tests/web/run.sh against the simulated Brick, never against hardware):
 *   ?sim=ws://127.0.0.1:8765/adb  ADB over a WebSocket to installer/tests/web/fake_adbd.py instead of WebUSB
 *   &zip=URL   fetch the release archive from URL       &opfs   write backups to the origin-private file system
 *   &yes       answer every question "yes"              &auto=install|restore   start at once, report to /result
 *   &apps=a,b  the appliances chosen                    &sounds=URL   fetch ARSONIST's sounds from URL
 */
import {
  Adb, AdbDaemonTransport, AdbDaemonWebUsbDeviceManager, AdbDaemonWebUsbDevice, AdbWebCredentialStore,
  AdbPacketSerializeStream, MaybeConsumable, pipeFrom, unzipSync, sha256,
} from "./vendor/webadb.js";

const DEV_STAGE = "/mnt/UDISK/amalthea-install";
const DEV_BACKUP = "/mnt/UDISK/amalthea-stock-backup";
const DEV_SESSIONS = "/mnt/UDISK/tracker-linux";
const TESTED_KERNEL = "#804";      // stock firmware 1.0.6 (December 2024)
const REPO = "nzimas/amalthea";

const Q = new URLSearchParams(location.search);
const SIM = Q.get("sim");
const YES = SIM !== null && Q.has("yes");
const OPFS = SIM !== null && Q.has("opfs");
const $ = (id) => document.getElementById(id);
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const hex = (b) => Array.from(b, (x) => x.toString(16).padStart(2, "0")).join("");
const td = new TextDecoder();
const mb = (n) => (n / 1048576).toFixed(n < 10485760 ? 1 : 0) + " MB";

/* ---------- the log (hidden unless opened) ---------- */
const transcript = [];
const t0 = Date.now();
function log(text) {
  const s = ((Date.now() - t0) / 1000).toFixed(1).padStart(6);
  const line = `${s}s  ${text}`;
  transcript.push(line);
  $("in-log").textContent += line + "\n";
}
class Stop extends Error {}
const die = (t) => { throw new Stop(t); };

/* ---------- phases, the bar and the status line ---------- */
let phases = [], current = -1, frac = 0, estimate = null;
function plan(names) {
  phases = names; current = -1; frac = 0;
  const ol = $("in-phases"); ol.innerHTML = "";
  for (const n of names) { const li = document.createElement("li"); li.textContent = n; ol.append(li); }
}
function phase(name, status) {
  const i = phases.indexOf(name);
  if (i < 0) return;
  current = i; frac = 0; estimate = null;
  [...$("in-phases").children].forEach((li, k) => li.className = k < i ? "done" : k === i ? "now" : "");
  log("== " + name);
  now(status || name);
  draw();
}
function now(text) { $("in-now").textContent = text; }
function draw() {
  const n = Math.max(1, phases.length);
  const pct = Math.round(100 * Math.min(1, (Math.max(0, current) + Math.min(frac, 1)) / n));
  $("in-bar-fill").style.width = pct + "%";
  $("in-pct").textContent = current >= 0 ? pct + " %" : "";
}
/* a measured step: done of total; an unmeasured one: an estimate that eases toward the end of the phase */
function progress(label, done, total) {
  if (label === null) { estimate = null; return; }
  if (total) { estimate = null; frac = done / total; now(label); draw(); return; }
  now(label);
}
function expect(label, seconds) {
  now(label);
  const start = Date.now(), from = frac, id = {};
  estimate = id;
  (async () => {
    while (estimate === id) {
      const t = (Date.now() - start) / 1000;
      frac = from + (0.95 - from) * (1 - Math.exp(-t / seconds));
      draw();
      await sleep(250);
    }
  })();
}
function finishPhases() {
  current = phases.length; frac = 0; estimate = null;
  [...$("in-phases").children].forEach((li) => li.className = "done");
  draw();
}

/* a question: one line and its buttons, answered inside the click (so it may open a picker) */
function ask(text, buttons, onClick) {
  return new Promise((resolve, reject) => {
    const box = $("in-ask"); box.hidden = false; box.innerHTML = "";
    const p = document.createElement("p"); p.textContent = text; box.append(p);
    log("? " + text);
    for (const b of buttons) {
      const btn = document.createElement("button");
      btn.type = "button"; btn.className = "btn" + (b === buttons[0] ? " primary" : "");
      btn.textContent = b;
      btn.addEventListener("click", async () => {
        box.querySelectorAll("button").forEach((x) => (x.disabled = true));
        log("  -> " + b);
        try { resolve(onClick ? await onClick(b) : b); } catch (e) { reject(e); }
        box.hidden = true; box.innerHTML = "";
      });
      box.append(btn);
    }
  });
}
async function confirm(text, yes = "Continue") {
  if (YES) { log(text + " -> yes (test mode)"); return; }
  if ((await ask(text, [yes, "Cancel"])) !== yes) die("Cancelled. Nothing was changed.");
}

/* ---------- the release archive ---------- */
let pkg = null;    // { build, board, files: Map(name -> Uint8Array) }
const BOARD_NAME = { TG3040: "Brick", TG4040: "Brick Pro" };

async function hashBytes(b) { return hex(new Uint8Array(await crypto.subtle.digest("SHA-256", b))); }

async function loadZip(bytes, name) {
  let entries;
  try { entries = unzipSync(bytes, { filter: (f) => /\/payload\/[^/]+$/.test(f.name) }); }
  catch (e) { throw new Stop("That is not an Amalthea download."); }
  const files = new Map();
  for (const [path, data] of Object.entries(entries)) files.set(path.split("/").pop(), data);
  for (const f of ["BUILD", "SHA256SUMS", "amalthea-device.sh", "busybox", "amalthea-boot.img", "amalthea-rootfs.img.gz",
                   "rootfs.sha256", "boot.sha256", "amalthea"])
    if (!files.has(f)) throw new Stop("That is not an Amalthea download.");
  // the machine it is for (payload/BOARD; downloads before the Brick Pro have none and are the Brick's)
  const board = files.has("BOARD") ? td.decode(files.get("BOARD")).trim() : "TG3040";
  if (!BOARD_NAME[board]) throw new Stop("That download is for a machine this installer does not know.");
  if (board === "TG3040" && !files.has("usb_f_uac2.ko")) throw new Stop("That is not an Amalthea download.");
  for (const line of td.decode(files.get("SHA256SUMS")).split("\n")) {
    const [sum, f] = line.trim().split(/\s+/);
    if (!sum) continue;
    if (!files.has(f) || (await hashBytes(files.get(f))) !== sum) throw new Stop("The download is damaged. Download it again.");
  }
  return { build: td.decode(files.get("BUILD")).trim(), board, files, name };
}

async function choosePackage(file) {
  const drop = $("in-drop"), text = $("in-drop-text");
  drop.className = "in-drop busy"; text.textContent = "Checking…";
  try {
    pkg = await loadZip(new Uint8Array(await file.arrayBuffer()), file.name);
    drop.className = "in-drop good";
    text.textContent = `Build ${pkg.build} for the ${BOARD_NAME[pkg.board]} ✓` + (latest && Number(pkg.build) < Number(latest) ? ` (build ${latest} is out)` : "");
    log(`archive ${file.name}: build ${pkg.build} (${pkg.board}), ${pkg.files.size} files verified`);
  } catch (e) {
    pkg = null; drop.className = "in-drop bad"; text.textContent = e.message;
    log(`archive ${file.name}: ${e.message}`);
  }
  ready();
}

/* ---------- the appliances chosen, and ARSONIST's sounds ---------- */
const SOUNDS_TAG = "arsonist-sounds-1";
const APPS = ["tracker", "fx-rack", "lifeblood", "recorder", "harvester", "granola", "drumatic", "arsonist", "parliament", "attic", "plexus", "universe", "vault", "orchestra", "fireflies", "seance"];
/* What the Brick reads: the appliances chosen, one a line. PARLIAMENT came after build 158, whose files never named it
   (so a file without it still shows it): left out, it is written as "!parliament". ATTIC, PLEXUS, UNIVERSE, VAULT, ORCHESTRA, FIREFLIES and SEANCE likewise. */
function appliancesText() {
  const c = chosen();
  return c.concat(c.includes("parliament") ? [] : ["!parliament"], c.includes("attic") ? [] : ["!attic"], c.includes("plexus") ? [] : ["!plexus"], c.includes("universe") ? [] : ["!universe"], c.includes("vault") ? [] : ["!vault"], c.includes("orchestra") ? [] : ["!orchestra"], c.includes("fireflies") ? [] : ["!fireflies"], c.includes("seance") ? [] : ["!seance"]).join("\n") + "\n";
}
let sounds = null;     // { file, entries: Map(name -> { start, size }), sums, stamp, total }
function chosen() { return [...document.querySelectorAll("#in-apps input")].filter((i) => i.checked).map((i) => i.value); }
function wantsArsonist() { return chosen().includes("arsonist"); }
function showChoice() {
  $("in-sounds").hidden = !wantsArsonist();
  try { localStorage.setItem("amalthea-apps", JSON.stringify({ apps: chosen(), known: APPS })); } catch { /* private mode */ }
  ready();
}

/* A stored (uncompressed) zip, read from its central directory: each file is a slice of the archive, so
   1.9 GB never has to be held in memory. */
async function storedZip(file) {
  const bytes = async (a, b) => new DataView(await file.slice(a, b).arrayBuffer());
  const tailAt = Math.max(0, file.size - 65557), tail = await bytes(tailAt, file.size);
  let e = -1;
  for (let i = tail.byteLength - 22; i >= 0; i--) if (tail.getUint32(i, true) === 0x06054b50) { e = i; break; }
  if (e < 0) throw new Stop("That is not ARSONIST's sounds.");
  const count = tail.getUint16(e + 10, true), cdSize = tail.getUint32(e + 12, true), cdAt = tail.getUint32(e + 16, true);
  const cd = await bytes(cdAt, cdAt + cdSize), entries = new Map();
  for (let i = 0, k = 0; k < count; k++) {
    if (cd.getUint32(i, true) !== 0x02014b50) throw new Stop("That is not ARSONIST's sounds.");
    const method = cd.getUint16(i + 10, true), size = cd.getUint32(i + 20, true), n = cd.getUint16(i + 28, true);
    const extra = cd.getUint16(i + 30, true), note = cd.getUint16(i + 32, true), at = cd.getUint32(i + 42, true);
    const name = td.decode(new Uint8Array(cd.buffer, cd.byteOffset + i + 46, n));
    i += 46 + n + extra + note;
    if (name.endsWith("/")) continue;
    if (method !== 0) throw new Stop("That is not ARSONIST's sounds.");
    const local = await bytes(at, at + 30);
    entries.set(name.split("/").pop(), { start: at + 30 + local.getUint16(26, true) + local.getUint16(28, true), size });
  }
  return entries;
}

async function chooseSounds(file) {
  const drop = $("in-sounds-drop"), text = $("in-sounds-text");
  drop.className = "in-drop busy"; text.textContent = "Checking…";
  try {
    const entries = await storedZip(file), sumsAt = entries.get("SHA256SUMS");
    if (!sumsAt) throw new Stop("That is not ARSONIST's sounds.");
    const sums = await file.slice(sumsAt.start, sumsAt.start + sumsAt.size).text();
    let total = 0, packs = 0;
    for (const line of sums.split("\n")) {
      const [sum, name] = line.trim().split(/\s+/);
      if (!sum) continue;
      if (!entries.has(name) || !/^[A-Za-z0-9._-]+$/.test(name)) throw new Stop("That is not ARSONIST's sounds.");
      total += entries.get(name).size; packs += name.endsWith(".arsn") ? 1 : 0;
    }
    if (!packs) throw new Stop("That is not ARSONIST's sounds.");
    sounds = { file, entries, sums, total, stamp: (await hashBytes(new TextEncoder().encode(sums))).slice(0, 16) };
    drop.className = "in-drop good"; text.textContent = `ARSONIST's sounds ✓ (${mb(total)})`;
    log(`sounds ${file.name}: ${packs} packs, ${mb(total)}, stamp ${sounds.stamp}`);
  } catch (e) {
    sounds = null; drop.className = "in-drop bad"; text.textContent = e.message;
    log(`sounds ${file.name}: ${e.message}`);
  }
  ready();
}

let latest = null;
async function latestRelease() {
  // The API answers cross-origin; GitHub's release storage does not, so the file is downloaded, then chosen.
  try {
    const j = await (await fetch(`https://api.github.com/repos/${REPO}/releases/latest`)).json();
    const a = j.assets.find((x) => /^amalthea-\d+(-installer)?\.zip$/.test(x.name));
    latest = (j.tag_name || "").replace(/^build-/, "");
    $("in-download").href = a.browser_download_url;
    $("in-download").textContent = `Download build ${latest}`;
    $("in-download-size").textContent = mb(a.size);
    const pro = j.assets.find((x) => /^amalthea-\d+-installer-tg4040\.zip$/.test(x.name));
    if (pro) { $("in-download-pro").href = pro.browser_download_url; $("in-download-pro-size").textContent = mb(pro.size); }
  } catch { /* offline or rate-limited: the link to the latest release still works */ }
  try {
    const j = await (await fetch(`https://api.github.com/repos/${REPO}/releases/tags/${SOUNDS_TAG}`)).json();
    const a = j.assets.find((x) => /\.zip$/.test(x.name));
    $("in-sounds-download").href = a.browser_download_url;
    $("in-sounds-size").textContent = mb(a.size);
  } catch { /* the releases page still lists it */ }
}

/* ---------- the connection ---------- */
const credentials = new AdbWebCredentialStore("Amalthea installer");
const usb = SIM ? null : AdbDaemonWebUsbDeviceManager.BROWSER;
let adb = null, serial = "";

/* ADB packets over a WebSocket (test only): the same AdbDaemonConnection shape as the WebUSB one */
function wsDevice(url) {
  return {
    serial: "SIMSERIAL01",
    async connect() {
      const ws = new WebSocket(url);
      ws.binaryType = "arraybuffer";
      await new Promise((ok, bad) => { ws.onopen = ok; ws.onerror = () => bad(new Error("simulated Brick not reachable")); });
      let buf = new Uint8Array(0);
      const readable = new ReadableStream({
        start(c) {
          ws.onmessage = (ev) => {
            const d = new Uint8Array(ev.data), nb = new Uint8Array(buf.length + d.length);
            nb.set(buf); nb.set(d, buf.length); buf = nb;
            while (buf.length >= 24) {
              const v = new DataView(buf.buffer, buf.byteOffset, 24), n = v.getUint32(12, true);
              if (buf.length < 24 + n) break;
              c.enqueue({ command: v.getUint32(0, true), arg0: v.getUint32(4, true), arg1: v.getUint32(8, true),
                          payloadLength: n, checksum: v.getUint32(16, true), magic: v.getUint32(20, true),
                          payload: buf.slice(24, 24 + n) });
              buf = buf.slice(24 + n);
            }
          };
          ws.onclose = () => { try { c.close(); } catch {} };
        },
        cancel() { ws.close(); },
      });
      const writable = pipeFrom(new MaybeConsumable.WritableStream({
        write(chunk) { if (ws.readyState === 1) ws.send(chunk.slice()); },
        close() { ws.close(); },
      }), new AdbPacketSerializeStream());
      return { readable, writable };
    },
  };
}

async function open(device) {
  let connection;
  try { connection = await device.connect(); }
  catch (e) {
    if (e instanceof AdbDaemonWebUsbDevice.DeviceBusyError)
      die("Another program is using the Brick (adb, Android Studio, another tab). Close it and try again.");
    throw e;
  }
  const transport = await AdbDaemonTransport.authenticate({ serial: device.serial, connection, credentialStore: credentials });
  serial = device.serial;
  log(`connected to ${serial}`);
  return new Adb(transport);
}

async function findDevice(prefer) {
  if (SIM) return wsDevice(SIM);
  const list = await usb.getDevices();
  return list.find((d) => d.serial === prefer) || (list.length === 1 ? list[0] : null);
}

/* the first connection: the browser's device chooser, inside the click */
async function connectChosen() {
  if (SIM) return open(wsDevice(SIM));
  const device = await usb.requestDevice();
  if (!device) die("No Brick was chosen.");
  return open(device);
}

/* after a reboot: wait for the Brick to come back; if the browser lost permission for it, ask for a click */
async function waitForBrick(seconds) {
  const until = Date.now() + seconds * 1000;
  let asked = null, shownAt = Date.now() + 45000;
  while (Date.now() < until) {
    try {
      const d = await findDevice(serial);
      if (d) return await withTimeout(open(d), 15000, "no ADB answer");
    } catch (e) { if (e instanceof Stop) throw e; log(`  waiting: ${e.message || e}`); }
    if (!SIM && !asked && Date.now() > shownAt) {
      asked = ask("Choose the Brick again.", ["Choose the Brick"], async () => { const d = await usb.requestDevice(); return d ? open(d) : null; })
        .catch(() => null);
      asked.then((a) => { if (a) asked.done = a; });
    }
    if (asked && asked.done) { $("in-ask").hidden = true; return asked.done; }
    await sleep(2000);
  }
  die("The Brick did not come back. Check the cable, then press Install again.");
}

function withTimeout(p, ms, what) {
  return Promise.race([p, sleep(ms).then(() => { throw new Error(what); })]);
}

async function disconnect() {
  const a = adb; adb = null;
  if (a) await withTimeout(a.close(), 3000, "close").catch(() => {});
}

/* ---------- ADB operations ---------- */
async function shell(cmd) {
  return (await adb.createSocketAndWait("shell:" + cmd)).replace(/\r/g, "");
}

async function withSync(fn) {
  const sync = await adb.sync();
  try { return await fn(sync); } finally { await sync.dispose().catch(() => {}); }
}

/* a stream that counts what passes through it (for the bar) and hashes it */
function meter(label, total, hash) {
  let done = 0, shown = 0;
  return new TransformStream({
    transform(chunk, c) {
      if (hash) hash.update(chunk);
      done += chunk.length;
      if (done - shown > 1048576 || done === total) { shown = done; progress(`${label} — ${mb(done)} of ${mb(total)}`, done, total); }
      c.enqueue(chunk);
    },
  });
}

async function push(sync, name, blob, path, mode = 0o644, label = "Copying to the Brick", base = 0, total = 0) {
  let done = 0;
  const count = new TransformStream({ transform(chunk, c) {
    done += chunk.length;
    if (total) progress(`${label} — ${mb(base + done)} of ${mb(total)}`, base + done, total);
    c.enqueue(chunk);
  } });
  try {
    await sync.write({ filename: path, file: blob.stream().pipeThrough(count), permission: mode,
                       mtime: Math.floor(Date.now() / 1000) });
  } catch (e) { die(`Could not copy ${name} to the Brick (${e.message}).`); }
  log(`  copied ${name} (${mb(blob.size)})`);
}

async function pushInstaller() {
  await shell(`mkdir -p ${DEV_STAGE}`);
  let total = 0; for (const [, d] of pkg.files) total += d.length;
  let base = 0;
  await withSync(async (sync) => {
    for (const [name, data] of pkg.files) {
      await push(sync, name, new Blob([data]), `${DEV_STAGE}/${name}`, 0o644, "Copying Amalthea to the Brick", base, total);
      base += data.length;
    }
  });
  progress(null);
  await shell(`chmod 755 ${DEV_STAGE}/busybox`);
}

/* device COMMAND: run the device-side script; its LOG lines go to the log; fail on RESULT=FAIL */
let OUT = "";
async function device(cmd, label, seconds) {
  log(`$ amalthea-device.sh ${cmd}`);
  if (label) expect(label, seconds || 30);
  try { OUT = await shell(`${DEV_STAGE}/busybox sh ${DEV_STAGE}/amalthea-device.sh ${cmd}`); }
  finally { if (label) progress(null); }
  for (const l of OUT.split("\n")) if (l.startsWith("LOG ")) log("  " + l.slice(4));
  const result = OUT.split("\n").filter((l) => l.startsWith("RESULT=")).pop() || "";
  log("  " + (result || "(no result)"));
  if (result === "RESULT=OK") return;
  if (result.startsWith("RESULT=FAIL")) die(result.slice(12));
  log(OUT);
  die("The Brick did not answer as expected.");
}

let P = {};
async function probe() {
  await device("probe");
  const val = (k) => (OUT.split("\n").find((l) => l.startsWith(k + "=")) || "").slice(k.length + 1);
  P = { HW: val("HW"), SYSTEM: val("SYSTEM"), KERNEL: val("KERNEL"), STOCK: val("STOCK_VERSION"), BATTERY: val("BATTERY"),
        BACKUP: val("BACKUP"), MODE: val("MODE"), BOOT_CURRENT: val("BOOT_CURRENT"), INSTALLED_ROOT: val("INSTALLED_ROOT"),
        REASON: val("RECOVERY_REASON") };
  log(`  ${serial}: ${P.HW}, ${P.SYSTEM} system, kernel ${P.KERNEL}, battery ${P.BATTERY}%`);
}

function needBattery() {
  if (!(Number(P.BATTERY) >= 50)) die(`The battery is at ${P.BATTERY} %. Charge the Brick to 50 %, then press Install again.`);
}

async function reboot(cmd) {
  // the daemon dies with the system: the command never answers, the connection just goes away
  log(`$ ${cmd}`);
  await withTimeout(shell(cmd), 8000, "rebooting").catch(() => {});
  await disconnect();
}

/* ---------- the computer's folder (File System Access API) ---------- */
let folder = null;
async function needFolder(why) {
  if (folder) return folder;
  if (OPFS) return (folder = await navigator.storage.getDirectory());
  const pick = async () => (folder = await window.showDirectoryPicker({ id: "amalthea", mode: "readwrite", startIn: "documents" }));
  await ask(why, ["Choose a folder", "Cancel"], (b) => (b === "Cancel" ? die("Cancelled. Nothing was changed.") : pick()));
  log(`  folder: ${folder.name}`);
  return folder;
}

async function fileIn(dir, name) {
  try { return await (await dir.getFileHandle(name)).getFile(); } catch { return null; }
}

async function hashFile(file, label) {
  const h = sha256.create();
  await file.stream().pipeThrough(meter(label, file.size, h)).pipeTo(new WritableStream());
  return hex(h.digest());
}

/* every "sum  name" line of SHA256SUMS against the files next to it */
async function checkSums(dir) {
  const sums = await fileIn(dir, "SHA256SUMS");
  if (!sums) return false;
  for (const line of (await sums.text()).split("\n")) {
    const [sum, name] = line.trim().split(/\s+/);
    if (!sum) continue;
    const f = await fileIn(dir, name);
    if (!f || (await hashFile(f, "Checking the backup")) !== sum) { progress(null); return false; }
  }
  progress(null);
  return true;
}

async function pullTo(sync, path, dir, name, optional, label, base = 0, total = 0) {
  const fh = await dir.getFileHandle(name, { create: true });
  const w = await fh.createWritable();
  const h = sha256.create();
  let done = 0, shown = 0;
  try {
    const reader = sync.read(path).getReader();
    for (;;) {
      const { value, done: end } = await reader.read();
      if (end) break;
      h.update(value); await w.write(value); done += value.length;
      if (done - shown > 2097152) { shown = done; if (total) progress(`${label} — ${mb(base + done)} of ${mb(total)}`, base + done, total); }
    }
    await w.close();
  } catch (e) {
    await w.abort().catch(() => {});
    await dir.removeEntry(name).catch(() => {});
    if (optional) return null;
    die(`Could not copy ${name} from the Brick (${e.message}).`);
  }
  log(`  saved ${name} (${mb(done)})`);
  return hex(h.digest());
}

async function pullStockBackup() {
  const top = await needFolder("Where should the stock backup go? Keep that folder: it is how you go back to stock.");
  const dest = await top.getDirectoryHandle(`backup-${serial}`, { create: true });
  if (await checkSums(dest)) { log(`  a verified backup is already in ${top.name}/backup-${serial}`); return; }
  const got = {};
  const total = 15728640 + 524288000;   // the boot and root partitions
  let base = 0;
  await withSync(async (sync) => {
    for (const f of ["SHA256SUMS", "stock-version.txt", "stock-boot.img", "stock-rootfs.img"]) {
      got[f] = await pullTo(sync, `${DEV_BACKUP}/${f}`, dest, f, false, "Saving the backup to this computer", base, total);
      if (f === "stock-boot.img") base += 15728640;
    }
  });
  progress(null);
  const sums = await (await fileIn(dest, "SHA256SUMS")).text();
  for (const line of sums.split("\n")) {
    const [sum, name] = line.trim().split(/\s+/);
    if (sum && got[name] !== sum) die("The saved backup does not match the Brick's. Press Install again.");
  }
  log(`  backup in ${top.name}/backup-${serial}`);
}

async function backupSessions() {
  const top = await needFolder("Where should a copy of your saved sessions go?");
  const d = new Date(), p = (n) => String(n).padStart(2, "0");
  const name = `sessions-${serial}-${d.getFullYear()}${p(d.getMonth() + 1)}${p(d.getDate())}-${p(d.getHours())}${p(d.getMinutes())}${p(d.getSeconds())}`;
  const dest = await top.getDirectoryHandle(name, { create: true });
  const items = ["session-slots", "fx-session-slots", "lifeblood-session-slots", "studio-session-slots", "granola-session-slots", "drumatic-session-slots", "arsonist-session-slots", "parliament-session-slots", "attic-session-slots", "plexus-session-slots", "universe-session-slots", "vault-session-slots", "fireflies-session-slots", "seance-session-slots", "session.amalthea", "device-settings.amalthea", "bluetooth.amalthea", "appliances.amalthea"];
  await withSync(async (sync) => {
    for (const [k, f] of items.entries()) {
      progress(`Saving your sessions to this computer`, k, items.length);
      await pullTo(sync, `${DEV_SESSIONS}/${f}`, dest, f, true, "");
    }
  });
  progress(null);
  log(`  sessions in ${top.name}/${name}`);
}

/* ---------- the appliances and ARSONIST's sounds on the Brick ---------- */
let CARD = "", copySounds = false;
async function cardState() {
  await device("card");
  const val = (k) => (OUT.split("\n").find((l) => l.startsWith(k + "=")) || "").slice(k.length + 1);
  return { card: val("CARD"), free: Number(val("FREE_KB") || 0) * 1024, stamp: val("PACKS") };
}

/* before anything changes: is everything there that the choice needs? */
async function checkChoice() {
  copySounds = false;
  log(`appliances: ${chosen().join(", ")}`);
  if (!wantsArsonist()) return;
  const c = await cardState();
  CARD = c.card;
  if (!CARD) die("ARSONIST's sounds go on the SD card: put a card in the Brick, or untick ARSONIST. Nothing was changed.");
  if (sounds && c.stamp === sounds.stamp) { log("  ARSONIST's sounds: already on the card"); return; }
  if (!sounds) {
    if (c.stamp) { log(`  ARSONIST's sounds: on the card (${c.stamp})`); return; }
    die("This Brick does not have ARSONIST's sounds yet: drop them in step 2, or untick ARSONIST. Nothing was changed.");
  }
  copySounds = true;
}
function soundsPhase() { return copySounds ? ["ARSONIST's sounds"] : []; }

async function writeChoice() {
  await shell(`mkdir -p ${DEV_SESSIONS}`);
  await withSync((sync) => push(sync, "appliances.amalthea", new Blob([appliancesText()]), `${DEV_SESSIONS}/appliances.amalthea`));
}

async function sendSounds() {
  if (!copySounds) return;
  phase("ARSONIST's sounds");
  const dir = `${CARD}/AMALTHEA/ARSONIST`, need = sounds.total + 67108864;
  let c = await cardState();
  if (c.free < need) {     // the sounds there are replaced anyway: they make room first
    log("  making room: the old sounds go first");
    await shell(`rm -f ${dir}/*.arsn ${dir}/*.next ${dir}/PACKS.stamp`);
    c = await cardState();
  }
  if (c.free < need) die(`The SD card needs ${mb(need)} free for ARSONIST's sounds (it has ${mb(c.free)}).`);
  const names = [...sounds.sums.split("\n")].map((l) => l.trim().split(/\s+/)[1]).filter(Boolean);
  let base = 0;
  await withSync(async (sync) => {
    for (const name of names) {
      const at = sounds.entries.get(name);
      await push(sync, name, sounds.file.slice(at.start, at.start + at.size), `${dir}/${name}.next`, 0o644, "Copying ARSONIST's sounds", base, sounds.total);
      base += at.size;
    }
    await push(sync, "SHA256SUMS", new Blob([sounds.sums]), `${dir}/SHA256SUMS.next`);
    await push(sync, "PACKS.stamp", new Blob([sounds.stamp + "\n"]), `${dir}/PACKS.stamp.next`);
  });
  progress(null);
  await device("packs-commit", "Checking ARSONIST's sounds on the card", 180);
}

/* ---------- the flows ---------- */
async function waitForAmalthea() {
  expect("The Brick is restarting — leave it connected", 90);
  await sleep(SIM ? 3000 : 15000);
  adb = await waitForBrick(400);
  progress(null);
  await probe();
  if (P.SYSTEM === "amalthea" && P.MODE === "system") return;
  if (P.SYSTEM === "recovery") die(`The Brick stopped in recovery (${P.REASON || "no reason recorded"}). Nothing is lost: press Install again.`);
  die(`The Brick restarted into an unexpected state (${P.SYSTEM}, mode ${P.MODE || "none"}).`);
}

async function installFromStock() {
  plan(["Connect", ...soundsPhase(), "Back up", "Save backup", "Install", "Restart"]); phase("Connect");
  if (!P.KERNEL.includes(TESTED_KERNEL))
    await confirm(`This Brick has stock firmware ${P.STOCK || "unknown"}; Amalthea was made on 1.0.6. Continue?`);
  needBattery();
  await needFolder("Where should the stock backup go? Keep that folder: it is how you go back to stock.");
  await sendSounds();
  phase("Back up");
  await device("backup", "Backing up the stock system on the Brick", 150);
  phase("Save backup");
  await pullStockBackup();
  phase("Install");
  await device("stage", "Unpacking Amalthea on the Brick", 60);
  await writeChoice();
  await device("arm", "Writing the system", 20);
  phase("Restart");
  await reboot("reboot");
  await waitForAmalthea();
}

async function updateAmalthea() {
  plan(["Connect", "Save sessions", ...soundsPhase(), "Install", "Restart"]); phase("Connect");
  await confirm(`Update this Brick to build ${pkg.build}? Unsaved work on it will be lost.`, "Update");
  phase("Save sessions");
  await backupSessions();
  await sendSounds();
  phase("Install");
  await device("stage", "Unpacking Amalthea on the Brick", 60);
  await writeChoice();
  await probe();
  const want = td.decode(pkg.files.get("rootfs.sha256")).split(" ")[0];
  phase("Restart");
  if (P.INSTALLED_ROOT === want && P.BOOT_CURRENT === "yes") {
    log("the system is current: restarting the instruments only");
    await shell("kill -TERM $(pidof amalthea)").catch(() => {});
    return;
  }
  needBattery();
  await device("arm", "Writing the system", 20);
  await reboot("reboot");
  await waitForAmalthea();
}

async function retryFromRecovery() {
  plan(["Connect", "Install", "Restart"]); phase("Connect");
  log(`recovery: ${P.REASON || "no reason recorded"}`);
  await confirm("The last installation did not finish. Finish it now?", "Finish");
  phase("Install");
  await device("retry-install", "Writing the system", 60);
  phase("Restart");
  await reboot("reboot -f");
  await waitForAmalthea();
}

async function install() {
  log(`installer for build ${pkg.build}`);
  now("Copying Amalthea to the Brick");
  await pushInstaller();
  await probe();
  if (!BOARD_NAME[P.HW]) die("This is not a TRIMUI Brick or Brick Pro. Nothing was changed.");
  if (P.HW !== pkg.board)
    die(`This is a ${BOARD_NAME[P.HW]}, and the download is for the ${BOARD_NAME[pkg.board]}. Download Amalthea for the ${BOARD_NAME[P.HW]}. Nothing was changed.`);
  if (P.SYSTEM === "stock" || P.SYSTEM === "amalthea") await checkChoice();
  if (P.SYSTEM === "stock") return installFromStock();
  if (P.SYSTEM === "amalthea") return updateAmalthea();
  if (P.SYSTEM === "recovery") return retryFromRecovery();
  die("The Brick runs a system this installer does not know. Nothing was changed.");
}

async function localBackup() {
  const top = await needFolder(`Choose the folder that holds backup-${serial}.`);
  for (const dir of [await top.getDirectoryHandle(`backup-${serial}`).catch(() => null), top]) {
    if (!dir || !(await fileIn(dir, "SHA256SUMS"))) continue;
    if (!(await checkSums(dir))) die(`The backup in ${dir.name} is damaged.`);
    return dir;
  }
  die(`No backup of this Brick in ${top.name}.`);
}

async function restore() {
  plan(["Connect", "Prepare", "Write", "Restart"]); phase("Connect");
  log("restore the stock system");
  await pushInstaller();
  await probe();
  if (!BOARD_NAME[P.HW]) die("This is not a TRIMUI Brick or Brick Pro. Nothing was changed.");
  if (P.SYSTEM === "stock") { finishPhases(); return "This Brick already runs the stock system."; }
  if (P.SYSTEM === "amalthea") {
    await confirm("Remove Amalthea and put the stock system back? Your sessions stay on the Brick.", "Restore");
    phase("Prepare");
    if (P.BACKUP !== "present") {
      const dir = await localBackup();
      await shell(`mkdir -p ${DEV_BACKUP}`);
      const files = ["stock-boot.img", "stock-rootfs.img", "SHA256SUMS"], blobs = [];
      let total = 0; for (const f of files) { const b = await fileIn(dir, f); blobs.push(b); total += b.size; }
      let base = 0;
      await withSync(async (sync) => {
        for (const [k, f] of files.entries()) { await push(sync, f, blobs[k], `${DEV_BACKUP}/${f}`, 0o644, "Copying the backup to the Brick", base, total); base += blobs[k].size; }
      });
      progress(null);
    }
    await device("restore-prepare", "Preparing the Brick", 10);
    await reboot("reboot");
    expect("The Brick is restarting — leave it connected", 40);
    await sleep(SIM ? 2000 : 8000);
    adb = await waitForBrick(180);
    progress(null);
    await probe();
    if (P.SYSTEM !== "recovery") die(`The Brick did not restart into recovery (${P.SYSTEM}). Press Restore again.`);
  } else if (P.SYSTEM !== "recovery") die("The Brick runs a system this installer does not know. Nothing was changed.");
  phase("Write");
  await device("restore-write", "Writing the stock system — keep the cable connected", 70);
  phase("Restart");
  await reboot("reboot -f");
  expect("The Brick is restarting", 60);
  await sleep(SIM ? 2000 : 15000);
  try { adb = await waitForBrick(SIM ? 60 : 180); await probe(); } catch { P.SYSTEM = ""; }
  progress(null);
  return "The stock system is back.";
}

/* ---------- the page ---------- */
let busy = false;
function ready() {
  $("in-install").disabled = !(!busy && pkg && chosen().length);
  $("in-restore").disabled = !(!busy && pkg);
}

function end(ok, text) {
  const e = $("in-end"); e.hidden = false; e.className = "in-end " + (ok ? "good" : "bad");
  e.innerHTML = "";
  const h = document.createElement("p"); h.className = "in-end-title"; h.textContent = ok ? "Done" : "Something went wrong"; e.append(h);
  const p = document.createElement("p"); p.textContent = text; e.append(p);
  if (!ok) {
    const b = document.createElement("button"); b.type = "button"; b.className = "btn small"; b.textContent = "Show log";
    b.addEventListener("click", () => { $("in-logbox").open = true; $("in-logbox").scrollIntoView({ behavior: "smooth" }); });
    e.append(b);
  }
}

async function run(flow, name) {
  busy = true; ready();
  $("in-setup").hidden = true; $("in-run").hidden = false; $("in-end").hidden = true;
  plan(["Connect"]); phase("Connect", "Connecting to the Brick");
  let result = "ok", error = "";
  try {
    if (!adb) adb = await connectChosen();
    const message = await flow();
    finishPhases();
    now("");
    end(true, message || `Amalthea build ${pkg.build} is running on your Brick.`);
    log("done");
  } catch (e) {
    result = "fail"; error = e.message;
    estimate = null;
    const text = e instanceof Stop ? e.message : `${e.message || e}`;
    log("ERROR: " + text + (e instanceof Stop ? "" : "\n" + (e.stack || "")));
    now("");
    end(false, text);
    $("in-setup").hidden = false;
  } finally {
    await disconnect();
    busy = false; ready();
    if (SIM !== null && Q.has("auto")) fetch("/result", { method: "POST", body: JSON.stringify({ flow: name, result, error, log: transcript }) }).catch(() => {});
  }
}

function init() {
  const missing = [];
  if (!window.isSecureContext) missing.push("a secure page");
  if (!SIM && !navigator.usb) missing.push("WebUSB");
  if (!OPFS && !window.showDirectoryPicker) missing.push("folder access");
  if (missing.length) {
    $("in-support").hidden = false;
    $("in-support").textContent = "This browser cannot install Amalthea. Use Chrome or Edge on a computer.";
    log(`missing: ${missing.join(", ")}`);
    return;
  }
  if (SIM) { $("in-sim").hidden = false; $("in-sim").textContent = `Test mode: simulated Brick at ${SIM}.`; }
  $("in-zip").addEventListener("change", (e) => e.target.files[0] && choosePackage(e.target.files[0]));
  try {
    // (a choice kept before an appliance existed leaves the new one ticked)
    const saved = JSON.parse(localStorage.getItem("amalthea-apps") || "null");
    const apps = Array.isArray(saved) ? saved : saved && saved.apps, known = Array.isArray(saved) ? APPS.slice(0, 8) : saved && saved.known;
    if (Array.isArray(apps) && apps.length) for (const i of document.querySelectorAll("#in-apps input")) i.checked = apps.includes(i.value) || !(known || []).includes(i.value);
  } catch { /* none kept */ }
  if (SIM !== null && Q.get("apps")) for (const i of document.querySelectorAll("#in-apps input")) i.checked = Q.get("apps").split(",").includes(i.value);
  for (const i of document.querySelectorAll("#in-apps input")) i.addEventListener("change", showChoice);
  showChoice();
  $("in-sounds-zip").addEventListener("change", (e) => e.target.files[0] && chooseSounds(e.target.files[0]));
  const sdrop = $("in-sounds-drop");
  sdrop.addEventListener("dragover", (e) => { e.preventDefault(); sdrop.classList.add("over"); });
  sdrop.addEventListener("dragleave", () => sdrop.classList.remove("over"));
  sdrop.addEventListener("drop", (e) => { e.preventDefault(); sdrop.classList.remove("over"); const f = e.dataTransfer.files[0]; if (f) chooseSounds(f); });
  const drop = $("in-drop");
  drop.addEventListener("dragover", (e) => { e.preventDefault(); drop.classList.add("over"); });
  drop.addEventListener("dragleave", () => drop.classList.remove("over"));
  drop.addEventListener("drop", (e) => { e.preventDefault(); drop.classList.remove("over"); const f = e.dataTransfer.files[0]; if (f) choosePackage(f); });
  $("in-install").addEventListener("click", () => run(install, "install"));
  $("in-restore").addEventListener("click", () => run(restore, "restore"));
  $("in-copy").addEventListener("click", () => navigator.clipboard.writeText(`${navigator.userAgent}\n${transcript.join("\n")}`).then(() => ($("in-copy").textContent = "Copied")));
  latestRelease();
  ready();
  const zip = SIM !== null && Q.get("zip"), soundsUrl = SIM !== null && Q.get("sounds");
  const soundsReady = soundsUrl ? fetch(soundsUrl).then((r) => r.blob()).then((b) => chooseSounds(new File([b], soundsUrl.split("/").pop()))) : Promise.resolve();
  if (zip) soundsReady.then(() => fetch(zip)).then((r) => r.blob()).then((b) => choosePackage(new File([b], zip.split("/").pop()))).then(() => {
    const auto = Q.get("auto");
    if (auto === "install") run(install, "install");
    if (auto === "restore") run(restore, "restore");
  });
}
init();
