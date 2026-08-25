# companion-module-roland-VR6-HD

[English](README.md) | [日本語](README.ja.md)

Bitfocus Companion module for the **Roland VR-6HD** video switcher.

This repository packages the pre-built module (originally v1.0.1) so it can be
installed as a local/custom module in
[Bitfocus Companion](https://bitfocus.io/companion). It is built from, and
redistributes, the upstream project
[cloudnativedaysjp/companion-module-roland-vr6hd](https://github.com/cloudnativedaysjp/companion-module-roland-vr6hd)
by [Joseph Adams](https://github.com/josephdadams) and
[Kazuto Kusama](https://github.com/jacopen),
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
* Panel Switch - Press and Release (325 switches in one action — see
  [Panel Switch action](#panel-switch-action) below)
* Panel Switch (0BH, Experimental/Unverified) - Press (Don't Release) / Release /
  Press and Release

### Configuration

* Enter the IP address of the VR-6HD in the module's connection settings.
* The device is controlled over TCP port `8023`.

## Download

No git or GitHub knowledge needed — just download the ready-to-use package:

**➡️ [Download roland-vr6hd-companion-v1.2.0.tgz](https://raw.githubusercontent.com/kajisho5/companion-module-roland-VR6-HD/HEAD/dist/roland-vr6hd-companion-v1.2.0.tgz)**

Clicking that link downloads the `.tgz` file directly (no repository
browsing required). See [Installing in Companion](#installing-in-companion)
below for what to do with it.

## Installing in Companion

Companion (v3+) can load modules straight from a local folder without going
through the Companion module store. This is called a "local/dev module".

1. Locate Companion's module-local-dev directory:
   * **Windows:** `%AppData%\companion\module-local-dev\`
   * **macOS:** `~/Library/Application Support/companion/module-local-dev/`
   * **Linux:** `~/.local/share/companion/module-local-dev/`
2. Download the `.tgz` from the [Download](#download) section above and
   extract it (double-click on Windows/macOS, or `tar xzf
   roland-vr6hd-companion-v1.2.0.tgz` on Linux). It extracts to a
   `roland-vr6hd` folder.
3. Move that `roland-vr6hd` folder into the module-local-dev directory
   from step 1.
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

## Panel Switch action

Roland's V-120HD/V-160HD modules expose a "Press and Release Panel Switch"
action with one dropdown covering every physical panel button (PGM/A SW,
AUX SW, CUT SW, transition/mode buttons, etc.), because those switchers'
protocol lets you simulate a press of any physical button directly.

VR-6HD's official protocol (per Roland's
[VR-6HD Remote Control Guide](https://static.roland.com/assets/media/pdf/VR-6HD_Control_eng02_W.pdf))
has no equivalent generic "panel button" command area — each function
(PGM/PVW/Aux source select, Transition/Mix/Wipe type, Wipe Direction,
Macro, Memory Load/Save/Initialize) is its own directly-addressed "set
value" command, and Companion already runs any action once on a single
button press with no extra step needed.

**Panel Switch - Press and Release** consolidates all of those single-shot,
single-parameter commands into one action with a single "Switch" dropdown
(325 entries: `PGM: ...`, `PVW: ...`, `AUX: ...`, `Transition: ...`,
`Mix Type: ...`, `Wipe Type: ...`, `Wipe Direction: ...`, `Macro 1`–`Macro 100`,
`Memory 1`–`Memory 32: Load/Save/Initialize`), for a V-120HD/V-160HD-style
single browsing/picking experience. It reuses the exact same commands as the
module's existing dedicated actions (e.g. `Select PGM Source`) — nothing new
or unverified. Two-parameter matrix actions (Assign Input/Output, PnP & Key
source/type, DSK source/fill/type) are **not** included, since they need two
independent choices and don't map to a single fixed "switch".

### ⚠️ Experimental / unverified 0BH switches

The vendored `main.js` also contained an unused `CHOICES_SWITCHES` list
(addresses `0B0000`–`0B0052`) matching V-120HD/V-160HD's full physical panel
button list (PGM/A, PST/B, AUX, CUT, AUTO, MODE, SPLIT, PinP position, DSK,
MENU, SEQUENCER, etc.) almost item-for-item — but it was never wired into any
action, and **Roland's official VR-6HD address map has no `0BH` area at
all** (only `00H`/`01H`/`02H`/`0AH`/`0CH`/`10H`–`4FH`/`60H` are documented).
This strongly suggests it was copy-pasted from a V-60HD/V-120HD/V-160HD
sibling module during development and abandoned.

**`Panel Switch (0BH, Experimental/Unverified)`** exposes this data anyway
(Press / Release / Press and Release, using a guessed `01`=press,
`00`=release convention), in case it turns out to work on real hardware —
but it is **not confirmed against any official documentation**. Test
carefully against a real VR-6HD before relying on it, and expect some or
all of it to simply do nothing.

## Repository contents

This repo contains the built module output (the same format Companion loads
at runtime), not a build toolchain:

* `main.js` — bundled module entrypoint.
* `main.js.LICENSE.txt` — third-party license notices for bundled dependencies.
* `package.json` — module package metadata.
* `companion/manifest.json` — Companion module manifest (id, version, runtime info).
* `companion/HELP.md` — in-app help text shown by Companion.

## Credits & License

MIT License. Originally authored by
[Joseph Adams](https://github.com/josephdadams) and
[Kazuto Kusama](https://github.com/jacopen) as part of
[cloudnativedaysjp/companion-module-roland-vr6hd](https://github.com/cloudnativedaysjp/companion-module-roland-vr6hd).
All credit for the original module goes to them — this repository only
packages their build and adds the Press/Release and Panel Switch actions
documented above. See [LICENSE](LICENSE) for details.
