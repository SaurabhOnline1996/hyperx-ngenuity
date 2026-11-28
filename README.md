<h1 align="center">Hyperx Ngenuity - Peripheral Configuration Suite for Windows 10/11</h1>

<p align="center"><i>Hyperx Ngenuity is the official Windows utility for remapping keys, tuning EQ audio profiles, and setting polling rates on HyperX headsets, keyboards, and mice. This page documents the configuration paths, device modes, shortcuts, command-line flags, and known Windows 10/11 issues for admins and power users managing multi-profile rigs.</i></p>

<p align="center"><img src="https://img.shields.io/badge/Status-Working-166534?style=flat&labelColor=1f2328" alt="Status Working">&nbsp;&nbsp;<img src="https://img.shields.io/badge/Windows-10%20%7C%2011-0969da?style=flat&logo=windows&logoColor=white&labelColor=1f2328" alt="Windows 10 | 11">&nbsp;&nbsp;<img src="https://img.shields.io/badge/Type-Reference-7c3aed?style=flat&labelColor=1f2328" alt="Type Reference">&nbsp;&nbsp;<img src="https://img.shields.io/badge/License-MIT-2b8a3e?style=flat&labelColor=1f2328" alt="License MIT">&nbsp;&nbsp;<img src="https://img.shields.io/badge/Version-2026-2ea44f?style=flat&labelColor=1f2328" alt="Version 2026"></p>

<p align="center"><img src="./assets/cover.png" alt="Hyperx Ngenuity on Windows, reference page banner" width="100%"></p>

<p align="center">
  <a href="https://saurabhonline1996.github.io/hyperx-ngenuity/">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="./assets/Click-dark.svg">
      <img src="./assets/Click-light.svg" alt="Open reference page" width="300">
    </picture>
  </a>
</p>

<p align="center"><a href="#overview">Overview</a> &nbsp;|&nbsp; <a href="#requirements">Requirements</a> &nbsp;|&nbsp; <a href="#key-features">Key Features</a> &nbsp;|&nbsp; <a href="#configuration">Configuration</a> &nbsp;|&nbsp; <a href="#mode-comparison">Mode Comparison</a> &nbsp;|&nbsp; <a href="#keyboard-shortcuts">Keyboard Shortcuts</a> &nbsp;|&nbsp; <a href="#command-line-options">Command-Line Options</a> &nbsp;|&nbsp; <a href="#troubleshooting">Troubleshooting</a> &nbsp;|&nbsp; <a href="#faq">FAQ</a> &nbsp;|&nbsp; <a href="#notes">Notes</a></p>

## Overview

Hyperx Ngenuity consolidates device firmware settings, key remaps, audio equalization, and polling-rate control into one profile-managed application. The sections below describe how the build behaves once installed, where it persists state, and how to drive it from scripts.

### What It Does

Loads per-device profiles that bind key remaps, DPI stages, EQ curves, sidetone levels, and polling-rate values to whichever HyperX peripheral is attached. Profiles are stored locally and switched either through the tray icon, the profile carousel, or an assigned hardware hotkey.

### Who It Is For

System administrators deploying standardized peripheral configs across shared workstations, and gamers who keep separate profiles for competitive titles versus productivity. Anyone scripting profile swaps or validating polling-rate settings before a tournament will find the CLI and path references useful.

### What Ships in the Build

The installer bundles the Ngenuity host process, a background device service, firmware update payloads for supported hardware, and a helper binary used for headless profile import and export. No browser runtime is required beyond the WebView2 component Windows already provides.

## Requirements

| Spec | Minimum | Recommended |
|------|---------|-------------|
| OS | Windows 10 1909 (64-bit) | Windows 11 22H2 or later |
| CPU | Dual-core 2.0 GHz | Quad-core 3.0 GHz |
| RAM | 4 GB | 8 GB |
| GPU or display | 1280x720, DirectX 11 | 1920x1080, DirectX 12 |
| Storage | 500 MB free | 1 GB free (firmware cache) |
| Device link | USB 2.0 port | Direct USB 3.0 port, no hub |

## Key Features

* **Key Remapping** , binds any scancode to a macro, media key, or secondary function per profile.
* **EQ Profile Editing** , adjusts 10-band equalizer curves for HyperX headsets with presets saved alongside the device profile.
* **Polling Rate Control** , sets 125 Hz to 8000 Hz report intervals on supported mice and keyboards.
* **Profile Slots** , stores multiple named configurations and binds each to a hardware button or tray entry.
* **DPI Stage Tuning** , configures up to five sensitivity stages with independent X/Y values.
* **Firmware Updates** , pulls signed firmware payloads directly from the vendor update service.
* **Sidetone and Mic Gain** , exposes headset microphone monitoring levels through the audio panel.
* **Headless Import/Export** , moves profile JSON files between machines with the helper CLI.

## Configuration

### Configuration files and folders

| Path | Purpose |
|------|---------|
| `%LOCALAPPDATA%\HyperX\NGENUITY\` | Per-user application cache and UI state |
| `%APPDATA%\HyperX\NGENUITY\Profiles\` | User profile JSON files (keymaps, EQ, DPI) |
| `%PROGRAMDATA%\HyperX\NGENUITY\` | Machine-wide device database and firmware staging |
| `%PROGRAMDATA%\HyperX\NGENUITY\Logs\` | Service and host process logs |
| `%LOCALAPPDATA%\HyperX\NGENUITY\Cache\Firmware\` | Downloaded firmware payloads awaiting flash |
| `%APPDATA%\HyperX\NGENUITY\settings.json` | Tray behavior, auto-start, and update channel |

### Key settings

| Setting | Default | Notes |
|---------|---------|-------|
| Key remap active profile | Default | Applied on device connect; overridden by hardware hotkey |
| Polling rate | 1000 Hz | Range 125 to 8000 Hz on supported mice |
| EQ preset | Flat | Custom curves stored per profile, not globally |
| Auto-start with Windows | Enabled | Toggle in settings.json or tray menu |
| Update channel | Stable | Switch to Beta for early firmware |
| Log level | Info | Raise to Debug for HID enumeration issues |
| Telemetry | Enabled | Disable to stop anonymous usage reporting |

## Mode Comparison

| Mode | Profile storage | Max polling rate | Idle CPU | Best for |
|------|-----------------|------------------|----------|----------|
| Onboard memory (device) | Device flash, 1 slot | Hardware cap (1000 Hz typical) | 0% host | Shared PCs, tournaments |
| Ngenuity session | Local JSON, unlimited slots | Full 8000 Hz | ~1.5% | Tuning and testing |
| Headless CLI import | Exports to JSON then flashes | Hardware cap | <0.2% | Fleet deployment scripts |
| Guest mode (no login) | Session temporary | Full 8000 Hz | ~0.8% | Single-use setups |

## Keyboard Shortcuts

| Action | Shortcut |
|--------|----------|
| Open Ngenuity window | Ctrl + Alt + N |
| Cycle to next profile | Ctrl + Alt + PgDn |
| Cycle to previous profile | Ctrl + Alt + PgUp |
| Reload selected device | Ctrl + R |
| Export active profile | Ctrl + Shift + E |
| Import profile | Ctrl + Shift + I |
| Toggle sidetone monitoring | Ctrl + Alt + M |
| Open log folder | Ctrl + Shift + L |
| Quit to tray | Ctrl + Q |
| Close active dialog | Esc |

## Command-Line Options

| Flag | Argument | Purpose |
|------|----------|---------|
| `--profile` | `<name>` | Activates a named profile on connected devices |
| `--import` | `<file.json>` | Imports a profile JSON without launching the UI |
| `--export` | `<name> <file.json>` | Writes the named profile to disk |
| `--poll` | `<hz>` | Sets polling rate (125 to 8000) on supported hardware |
| `--channel` | `stable` or `beta` | Switches update channel before checking |
| `--list-devices` | none | Enumerates attached HyperX devices with firmware versions |
| `--log-level` | `info`, `debug` | Overrides stored log verbosity for the session |
| `--silent` | none | Suppresses tray balloon notifications |

```bash
ngenui.exe --profile "FPS-Rig" --poll 4000 --log-level debug --silent
```

| Exit Code | Meaning |
|-----------|---------|
| 0 | Success |
| 1 | Profile not found |
| 2 | Device not detected |
| 3 | Firmware mismatch |
| 4 | Log write failure |

## Troubleshooting

### Device not detected after Windows update

Peripheral vanishes from the device list following a cumulative update, usually after a USB host controller driver refresh.

1. Open Device Manager and expand Human Interface Devices.
2. Remove any stale HyperX Composite Device entries.
3. Unplug the peripheral and reconnect to a direct USB port.
4. Restart the HyperX NGENUITY Service from services.msc.
5. Confirm the device reappears in the app device list.

### Profile fails to apply on connect

Keybinds or EQ settings revert to Default whenever the device reconnects.

1. Check that the profile is not stored on onboard memory with a locked slot.
2. Open settings.json and verify auto-start is enabled.
3. Re-export the active profile and re-import it to reset the profile hash.
4. Confirm the hardware hotkey is not bound to a conflicting profile.
5. Toggle the device off and back on to force profile re-application.

### High polling rate causes audio crackling

Setting 4000 Hz or 8000 Hz on a keyboard introduces dropouts on shared USB controllers.

1. Move the peripheral to a separate USB controller port if available.
2. Lower polling to 2000 Hz and test audio playback.
3. Disable USB selective suspend in the active power plan.
4. Check the log folder for HID timeout entries and report them.

### Installer stalls on WebView2 dependency

Setup hangs waiting on the WebView2 Evergreen runtime under restricted network policies.

1. Pre-install WebView2 Evergreen Standalone from the Microsoft download catalog.
2. Run the Ngenuity installer from an offline payload if proxy blocks remain.
3. Verify the install completes and the tray icon appears.
4. Launch the app once to finalize device enumeration.

## FAQ

### Can I force a firmware rollback if a new drop breaks my keyboard layout?

Yes. Place the previous signed payload in the firmware cache folder, then run the helper with the silent flag and a channel override. The service validates the signature before flashing and logs the result to the Logs directory.

### Does the tray profile cycle respect profiles locked to onboard memory?

Profiles stored on onboard memory are skipped during tray cycling and require an explicit import. Only local JSON profiles respond to Ctrl + Alt + PgUp and PgDn unless the hardware hotkey is reassigned.

### How do I keep profile edits from syncing to a shared cloud account?

Set the profile store path to a local directory outside the synced folder and disable guest mode. Profiles remain per-user under `%APPDATA%`, so a separate Windows account isolates state cleanly.

## Notes

HyperX and NGENUITY are trademarks of HP Inc. This documentation describes observed behavior of the Windows build and is not affiliated with or endorsed by the vendor. Settings and paths may shift between firmware and app releases.