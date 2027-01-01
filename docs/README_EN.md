![Altematica](images/logo.png)

[日本語](README_JA.md) · [简体中文](README_ZH_CN.md) · [GitHub](https://github.com/rometet/Altematica)

# Build from Java schematics in Minecraft Bedrock

Project a Litematica `.litematic` or Bedrock `.mcstructure` file into your world on Windows. Aim at the next block and **Easy Place** picks the matching material from your inventory and helps you orient it. Projection and placement assistance work without a server mod.

**Using Altematica v26.60.5 or earlier?** Use the [migration ZIP](https://github.com/rometet/Altematica/releases/download/v26.60.6/Altematica-client-windows-x64-upgrade.zip) before replacing the old mod. [Upgrade steps](#upgrading)

[**Download for Windows x64**](https://github.com/rometet/Altematica/releases/download/v26.60.6/Altematica-client-windows-x64-en.zip) · [Japanese ZIP](https://github.com/rometet/Altematica/releases/download/v26.60.6/Altematica-client-windows-x64-jp.zip) · [v26.60.6 release notes](https://github.com/rometet/Altematica/releases/tag/v26.60.6)

Minecraft Bedrock **1.26.60.05** · LeviLamina Client **26.60.8**

![Alderwick Manor with a timber facade on the left and a cyan projection on the right](images/alderwick.png)

*The left half is built. The cyan projection shows where the remaining blocks go.*

## From roof stairs to whole floors

| Building task | Mode | What happens |
| --- | --- | --- |
| Alternate planks, stairs and slabs | **Easy Place** | Aim and place one block at a time. Protect your tool and food slots from automatic swaps. |
| Extend a wall or floor | **Fast Easy Place** | Switch manually to send up to four placement requests per tick from one slot when conditions allow. |
| Fill gaps nearby | **Range Place** | Place missing blocks within reach of the schematic area. |

Placement helpers are experimental. The world or server determines which requests succeed. Check server rules before using them.

## Track progress and plan your next supply run

![Japanese HUD showing build progress on the left and missing materials on the right](images/alderwick-hud.png)

The manor is **52% complete**. The list on the right shows **4,971 blocks across 14 types** still needed. For spruce planks alone, that’s 1,063 blocks, or 16 full stacks plus 39. The screenshot uses the Japanese interface.

## Install and place your first block

1. Match your Minecraft and [LeviLamina Client](https://github.com/LiteLDev/LeviLamina) versions above, or find a [compatible release](https://github.com/rometet/Altematica/releases). If upgrading, read the migration notes below first.
2. Close Minecraft. Extract one ZIP into the instance’s `mods/` folder. Check for `mods/Altematica/Altematica.dll`. The regular JP and EN packages differ only in their initial language.
3. Enter a world. Press **`Insert`** or type `Altematica` or `LHolo` in chat. Open **Schematic files** and load your schematic.
4. Move, rotate or mirror it in **Placements**. Choose visible layers in **Projection & layers**. Check **Materials** for missing supplies.
5. Review the experimental settings, select **Easy Place** and protect any slots you want to keep. Aim at a projected block and use the place control.

## Check your build

Open **Verifier** to find 🔵 missing blocks, 🔴 wrong blocks, 🟡 incorrect orientation or state, and 🟣 extra blocks. Adjust opacity or show one layer at a time to see inside a build. If the projection looks wrong, try disabling **Vibrant Visuals**.

| Action | Default shortcut |
| --- | --- |
| Move horizontally | `Ctrl + Arrow keys` |
| Move vertically | `Shift + ↑ / ↓` |
| Change visible layer | `Alt + ↑ / ↓` |
| Move along your view | `Alt + Mouse wheel` |

Saved key bindings take priority. You can manage multiple placements and export a selected area as `.mcstructure`.

## Materials and multiplayer

- **Silent Material Grab** is off by default. Enable it in the experimental settings, then hold `Alt` and right-click a chest to fetch missing supplies. It prioritizes existing stacks. Test with inexpensive items first. Disable it to restore normal chest interaction.
- Only [sharing schematics and placements](LHoloSync.md) requires LHoloSyncServer. [Praxis v0.1.7-rc.5 or later](https://github.com/rometet/praxis/releases/tag/v0.1.7-rc.5) adds HUD and hotkey controls.

## Upgrading

**Starting with v26.60.6**, close Minecraft and disable the old mod in the same LeviLauncher instance. Keep the old files. For Altematica v26.60.5 or older, import `Altematica-client-windows-x64-upgrade.zip` first. Overwriting the original mod before migration can erase its data. For LHolo, a regular JP or EN ZIP also works. Enable only the new mod and check your settings and schematics with `Insert`.

The first launch copies settings, placements and schematics into the instance’s `AltematicaData/` folder. Altematica takes priority over LHolo. The migration build appears as `AltematicaUpgrade`. For later updates, disable it, import the regular ZIP and enable only the new version. It reuses this folder. Other instances are separate.

Based on [MarmieQi/LHolo](https://github.com/MarmieQi/LHolo), maintained by rometet.

[Changelog](../CHANGELOG.md) · [Build from source](../SOURCE_BUILD.md) · [GPL v3](../LICENSE) · [Third-party notices](../THIRD_PARTY_NOTICES.md)
