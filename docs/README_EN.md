# Altematica | English Guide

## From planks to stairs without switching slots by hand

Building a roof from a schematic? Aim at the next block. Easy Place picks the matching material from your inventory and helps line up the block’s orientation, even as you move between planks, stairs and slabs.

For stairs and doors, Easy Place checks for a supporting face before swapping items. Protect your pickaxe and food slots to keep them out of automatic swaps.

### Choose how you place blocks

- Easy Place is the starting point for everyday building, especially when materials and directions change.
- Fast Easy Place is an optional mode for repetitive walls and floors. When conditions allow, it sends up to four placement requests per tick from one slot. Actual placement rates vary.
- Range Place fills nearby gaps in the schematic.

![Fast Easy Place · illustration](images/fast-easy-place.gif)

### Place your first block

1. Press Insert and load a .litematic or .mcstructure file.
2. Select your placement, choose Easy Place and review the experimental feature prompt.
3. Protect the slots you want to keep. Aim at a projected block and use the place control.

Switch modes manually as you build. Placement assistance works client-side. Check your server’s rules before using it. Only schematic sharing requires LHoloSyncServer. Praxis adds HUD and hotkey controls.

> [v26.60.3](https://github.com/rometet/Altematica/releases/tag/v26.60.3) is for Windows x64, Minecraft Bedrock 1.26.60.05 and LeviLamina Client 26.60.8. Download [Altematica-client-windows-x64-en.zip](https://github.com/rometet/Altematica/releases/download/v26.60.3/Altematica-client-windows-x64-en.zip). Keep your existing `config` and `schematics` folders when updating.

**Upgrading from LHolo** — Close Minecraft and move the old `mods/LHolo` folder outside `mods`. Install one ZIP, then copy only `config` and `schematics` into `mods/Altematica/`. When upgrading from v26.60.0, close the game, move `mods/Altematica/LHolo.dll` outside the mods folder, and install the new `Altematica.dll` and manifest together. Use [Praxis v0.1.7-rc.5](https://github.com/rometet/praxis/releases/tag/v0.1.7-rc.5) or later for integration. The English and Japanese downloads differ only in first-run language. Existing settings take priority. Both `Altematica` and `LHolo` open the menu in chat.

[日本語 / Project Home](../README.md) · [简体中文](README_ZH_CN.md) · [Releases](https://github.com/rometet/Altematica/releases)

**Altematica** is a client-side schematic projection and building-assistance mod for Minecraft Bedrock Edition on Windows, built on [LeviLamina Client](https://github.com/LiteLDev/LeviLamina). It supports Bedrock `.mcstructure` and Java Litematica `.litematic` files.

## Installation

1. Set up the matching Windows Minecraft and LeviLamina Client versions.
2. Download the appropriate Windows x64 client ZIP from [Releases](https://github.com/rometet/Altematica/releases).
3. Close Minecraft, back up any existing `mods/Altematica` folder, then extract the ZIP so that `mods/Altematica/Altematica.dll` exists inside the selected Minecraft instance.
4. Enter a world and press **`Insert`**, or type `Altematica` in chat, to open the menu.

## Features

| Feature | Description |
| --- | --- |
| Schematic projection | Load `.mcstructure` and `.litematic` files |
| Placement & transforms | Move, rotate, mirror, slice layers, and manage multiple placements |
| Block verification | Find missing, wrong-type, wrong-state, and extra blocks |
| Material lists & HUD | Check required materials and building progress |
| Display settings | Adjust opacity, comparison colors, outlines, and layers |
| Experimental helpers | Manual placement, Easy Place, range placement, and material fetching |
| Structure export | Export a selected region as `.mcstructure` |

**Verification colors:** Blue = missing; Red = wrong block type; Yellow = wrong orientation/state; Magenta = extra block.

## Quick start

1. Press **`Insert`** in a world.
2. Use **「ファイル」 (Files)** to browse and load a schematic.
3. Select the placement in **「配置」 (Placements)** and adjust coordinates, rotation, or mirroring in **「変形」 (Transform)**.
4. Use **「検証」 (Verifier)** and **「材料」 (Materials)** to track progress.

| Action | Default shortcut |
| --- | --- |
| Toggle menu | `Insert` |
| Move horizontally | `Ctrl + Arrow keys` |
| Move up/down | `Shift + ↑ / ↓` |
| Change visible layer | `Alt + ↑ / ↓` |
| Move along view direction | `Alt + Mouse wheel` (modifier is rebindable, Alt by default) |

Shortcuts can be changed in the menu. Existing saved settings take precedence over these defaults. This edition defaults to Japanese and has a centered menu; other interface languages are available.

## Experimental: Silent Material Grab

Starting with ja.12, you can enable **Silent Material Grab** under the Experimental tab (OFF by default). While a schematic shows missing materials, hold **`Alt` and right-click a chest** containing needed items to attempt a material transfer. No server-side add-on or manual marker file is required. Turn the setting OFF to restore ordinary chest interaction.

Some storage types and servers have not been verified. Test with inexpensive items first and respect server rules when using experimental building helpers.

## Notes

- Disable **Vibrant Visuals** if it interferes with projected rendering.
- The projection itself is client-only. Real block placement and item transfers are still controlled by the world/server.
- Back up important worlds before using prereleases. Screenshots from older Altematica versions may not represent this edition's current UI.

[Changelog](../CHANGELOG.md) · [Source/build information](../SOURCE_BUILD.md) · [License](../LICENSE) · [Third-party notices](../THIRD_PARTY_NOTICES.md)

This edition is maintained by rometet and based on [MarmieQi/LHolo](https://github.com/MarmieQi/LHolo). Only [shared schematics](LHoloSync.md) require LHoloSyncServer.
