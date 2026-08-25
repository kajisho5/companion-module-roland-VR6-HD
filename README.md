# companion-module-roland-VR6-HD

[English](README.md) | [日本語](README.ja.md)

Bitfocus Companion module for the **Roland VR-6HD** video switcher.

This repository packages the pre-built module (originally v1.0.1) so it can be
installed as a local/custom module in
[Bitfocus Companion](https://bitfocus.io/companion). It is built from, and
redistributes, the upstream project
[cloudnativedaysjp/companion-module-roland-vr6hd](https://github.com/cloudnativedaysjp/companion-module-roland-vr6hd),
with additional camera press/release actions patched in locally (see
[Press/Release camera actions](#pressrelease-camera-actions) below).

## What this module supports

* Run Macro
* Assign Input
* Assign Output
* Assign Aux
* PnP & Key Enable/Disable
* Set Transition Type
* Set Mix Type
* Set Wipe Type
* Set Wipe Direction
* Set PnP & Key Source
* Set PnP & Key Type
* Set DSK Key Source
* Set DSK Fill Source
* Set DSK Key Type
* Select PGM Source
* Select PVW Source
* Load / Save / Initialize Memory Trigger
* Camera Control - Pan / Tilt / Pan-Tilt Speed / Zoom / Focus / Auto Focus / Exposure
* Camera Control - Press (Don't Release) / Release / Press and Release

### Configuration

* Enter the IP address of the VR-6HD in the module's connection settings.
* The device is controlled over TCP port `8023`.

## Installing in Companion

Companion (v3+) can load modules straight from a local folder without going
through the Companion module store. This is called a "local/dev module".

1. Locate Companion's module-local-dev directory:
   * **Windows:** `%AppData%\companion\module-local-dev\`
   * **macOS:** `~/Library/Application Support/companion/module-local-dev/`
   * **Linux:** `~/.local/share/companion/module-local-dev/`
2. Create a subfolder there, e.g. `roland-vr6hd`.
3. Copy the contents of this repository (`main.js`, `main.js.LICENSE.txt`,
   `package.json`, and the `companion/` folder) into that subfolder.
4. Restart Companion (or use "Rescan for developer modules" in the
   Connections tab, if your Companion version supports it).
5. Add a new connection, search for "Roland VR-6HD", and configure the
   device's IP address.

## Press/release camera actions

The stock module only exposes Pan/Tilt/Zoom/Focus as single "set value"
actions (e.g. Direction: Left/Stop/Right), so getting a V-160HD/V-120HD-style
"hold to move, release to stop" button requires two separate actions on a
Companion button (one in the Press list, one in the Release list).

This build adds three convenience actions that mirror the V-120HD/V-160HD
"Panel Switch" naming, built on the same underlying VR-6HD protocol commands
(confirmed against Roland's official
[VR-6HD Remote Control Guide](https://static.roland.com/assets/media/pdf/VR-6HD_Control_eng02_W.pdf),
address `02H xxH 22H–26H`, which already has an explicit `STOP` value for
Pan/Tilt/Zoom/Focus):

* **Camera Control - Press (Don't Release)** — starts continuous movement
  (e.g. Pan Left). Assign to a button's **Press** actions.
* **Camera Control - Release** — sends the Stop value for the selected axis.
  Assign to the same button's **Release** actions.
* **Camera Control - Press and Release** — sends the move command, waits a
  configurable Hold Time (ms), then sends Stop — useful for a single "bump"
  tap instead of a press/hold button.

All three share a "Control" dropdown covering Pan Left/Right, Tilt Up/Down,
Zoom Wide/Tele (Slow/Fast), and Focus Near/Far.

## Repository contents

This repo contains the built module output (the same format Companion loads
at runtime), not a build toolchain:

* `main.js` — bundled module entrypoint.
* `main.js.LICENSE.txt` — third-party license notices for bundled dependencies.
* `package.json` — module package metadata.
* `companion/manifest.json` — Companion module manifest (id, version, runtime info).
* `companion/HELP.md` — in-app help text shown by Companion.

## Credits & License

MIT License. Originally authored by Joseph Adams and Kazuto Kusama as part of
[cloudnativedaysjp/companion-module-roland-vr6hd](https://github.com/cloudnativedaysjp/companion-module-roland-vr6hd).
See [LICENSE](LICENSE) for details.
