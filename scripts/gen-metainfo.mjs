import { readFileSync, writeFileSync } from "node:fs";
import { resolve } from "node:path";

const root = resolve(new URL("..", import.meta.url).pathname);
const source = resolve(root, "data/com.orbiscreen.host.metainfo.xml");
const target = resolve(root, "packaging/flatpak/com.orbiscreen.host.metainfo.xml");
const marker = "    <p>On KDE Plasma Wayland, Orbiscreen uses the KWin virtual-output protocol.";
const note = "    <p>Note: EVDI is a host kernel module and is not installed by the Flatpak. Virtual outputs on KDE Plasma use the KWin protocol without EVDI; on X11 or GNOME the host must provide EVDI or use an existing display.</p>\n";

const data = readFileSync(source, "utf8");
const lines = data.split("\n");
const index = lines.findIndex((line) => line.startsWith(marker));
if (index < 0) throw new Error(`metainfo source is missing the ${marker.trim()} line`);
lines.splice(index + 1, 0, note.trimEnd());
const generated = lines
  .join("\n")
  .replaceAll("/assets/screenshots/", "/assets/screenshots/flathub/");

const check = process.argv.includes("--check");
const current = (() => {
  try {
    return readFileSync(target, "utf8");
  } catch (error) {
    if (error.code === "ENOENT") return "";
    throw error;
  }
})();

if (generated === current) {
  if (check) console.log("Flatpak metainfo is current");
  process.exit(0);
}
if (check) {
  console.error("packaging/flatpak/com.orbiscreen.host.metainfo.xml is stale; run node scripts/gen-metainfo.mjs");
  process.exit(1);
}
writeFileSync(target, generated);
console.log("wrote packaging/flatpak/com.orbiscreen.host.metainfo.xml");
