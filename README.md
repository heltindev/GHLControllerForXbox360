<div align="center">

<img src="docs/banner.svg" alt="GHLController for Xbox 360 — six frets, one gamepad" width="100%">

[![Download](https://img.shields.io/badge/Download-GHLController.xex-4C9A48?style=for-the-badge)](https://github.com/heltindev/GHLControllerForXbox360/releases/download/v1.0.0/GHLController.xex)
[![Release](https://img.shields.io/github/v/release/heltindev/GHLControllerForXbox360?style=for-the-badge)](https://github.com/heltindev/GHLControllerForXbox360/releases/latest)
[![License](https://img.shields.io/badge/License-GPL--3.0-blue?style=for-the-badge)](LICENSE)

**Play Guitar Hero Live with a standard Xbox 360 controller.**

[Installation](#installation--step-by-step) · [Controls](#controller-guide) · [Build from source](#build-from-source) · [Troubleshooting](#troubleshooting)

</div>

> [!IMPORTANT]
> This community-made plugin is free. If you paid for it, we recommend requesting a refund from the seller. Developed by **@heltonleiras**.

## Features

| Play your way | Built for the community |
| --- | --- |
| Six-fret gamepad mapping | Free and open source (GPL-3.0) |
| Auto Strum and Manual Strum | English, Brazilian Portuguese and Spanish |
| Hero Power, Whammy and open notes | Native two-button options panel |
| D-pad game menu navigation | Y + B shortcut and startup notification |
| Physical guitar passthrough | Visual Studio 2010 source project |

## Requirements

- Xbox 360 with RGH/JTAG and a working DashLaunch installation.
- Your own copy of Guitar Hero Live for Xbox 360 and a standard Xbox 360 controller.
- Internal HDD recommended for installation and diagnostic logging.

| Supported game profiles | Value |
| --- | --- |
| Title ID | `41560920` |
| Media ID | `7B22125D` |
| Base execution version | `6` |
| Title update | TU7 (`0x706`) |

Other media IDs and versions are not verified by this build. Not for an unmodified retail Xbox 360, Xbox One, PlayStation or PC. Offline/local play is recommended; Xbox Live compatibility is not claimed.

## Installation — step by step

<img src="docs/install.svg" alt="Illustrated DashLaunch setup" width="100%">

1. Download **[GHLController.xex](https://github.com/heltindev/GHLControllerForXbox360/releases/download/v1.0.0/GHLController.xex)** from the latest release. You do not need the source ZIP to play.
2. Transfer the file to your Xbox using USB or your usual FTP method.
3. In Aurora or another file manager, create the `Plugin` folder on the internal HDD if needed. Copy the file to `Hdd1:\Plugin\GHLController.xex`.
4. Open **DashLaunch** and back up your existing launch.ini.
5. Expand **Plugins**, select a free slot (plugin1–plugin5) and press A. Browse to `Hdd:\Plugin\GHLController.xex`. Do not overwrite another needed plugin.
6. Press RB to reach the save/load page. Highlight the device containing your active launch.ini, press X to save, and check the on-screen button legend.
7. Fully power off the console and turn it on again. Launch Guitar Hero Live.

For updates, replace the XEX at the exact existing plugin path, avoid duplicate entries, and fully power-cycle the console.

## Controller guide

<img src="docs/controller.svg" alt="Xbox 360 controller mapping and Y plus B shortcut" width="100%">

| Fret row | Left | Middle | Right |
| --- | :---: | :---: | :---: |
| Black (top) | **LB** | **RB** | **X** |
| White (bottom) | **LT** | **RT** | **A** |

| Action | Button |
| --- | --- |
| Manual strum / open notes | D-pad up or down |
| Hero Power | Y |
| Whammy | Right stick (vertical) |
| Navigate game menus | D-pad up/down |
| Select / go back | LB / B |
| Pause | START |
| Open plugin panel | **Y + B simultaneously** |

The game menu mapping is distinct from the native Xbox dialog, which uses its standard A/B controls.

### Choose a mode

| Controller + Auto Strum | Controller + Manual Strum |
| --- | --- |
| Press a fret to generate an automatic strum. Release and press again for repeated notes. | Hold the required fret(s) and strum with D-pad up or down. |

The main panel has exactly two mode buttons. Press B to cancel without selecting a new mode. Physical guitars pass through without gamepad translation. To disable the plugin for gamepads, remove its DashLaunch entry and reboot.

### Languages and quick access

At each new game session, choose English (default), Brazilian Portuguese or Spanish, then acknowledge the free-project notice. The language is kept in RAM for that session. Exit and relaunch the game to choose another language.

Press **Y + B together** to reopen the main panel; release both buttons before using the shortcut again. The English startup notification also displays this shortcut.

## Build from source

Want to modify the plugin? All editable project files are in **[Visual Studio 2010](Visual%20Studio%202010/)**. [Download the current source ZIP](https://github.com/heltindev/GHLControllerForXbox360/archive/refs/heads/main.zip) to get the reorganized project.

| File | Purpose |
| --- | --- |
| [GHLController.sln](Visual%20Studio%202010/GHLController.sln) | Open this in Visual Studio 2010 |
| GHLController.vcxproj | C++ Makefile project and build configuration |
| plugin.cpp | Runtime hooks, panel flow and logging |
| input_adapter.h | Gamepad mapping and strum behavior |
| panel_text.h / panel_setup.h | Translations, panel labels and session setup |
| native_profiles.h | Supported game profile definitions |
| adapter_tests.cpp / test.ps1 | Host regression tests |
| build.ps1 / plugin.xml / verify_retail.py | Build, module configuration and XEX verification |

### Quick build

Install Visual Studio 2010 C++ tools, a legitimately obtained Xbox 360 SDK, Python 3 and XexTool separately. Set the SDK and XexTool paths in your environment, then open the solution and choose **Release | Win32 → Build Solution**. The Win32 configuration is the IDE wrapper; the actual target is Xbox 360 PowerPC.

For detailed setup, customization and testing, see the **[developer build guide](Visual%20Studio%202010/README.md)**.

Output: `Visual Studio 2010/Release/GHLController.xex`.

No proprietary SDK binaries, game files, dumps or third-party tools are distributed in this repository.

## Troubleshooting

<details>
<summary><b>The plugin does not load</b></summary>

Check the active DashLaunch plugin slot, file path, supported title/media/update and whether you fully powered off the console after replacing the file. Do not load two copies.
</details>

<details>
<summary><b>How do I verify the latest build?</b></summary>

The main panel title is GHLController R5 and it has two separate mode buttons. Check the event `plugin_started_r6_two_buttons` in `Hdd1:\Plugin\GHLController\log.txt`. Only obsolete panel-v1.cfg and panel-v1.tmp files in three known locations are removed by the legacy cleanup.
</details>

<details>
<summary><b>How do I uninstall?</b></summary>

Clear the GHLController slot in DashLaunch, save launch.ini, fully reboot, then delete the XEX if desired. Never unload the resident plugin during gameplay.
</details>

<details>
<summary><b>How do I report an issue?</b></summary>

Include Title ID, Media ID, title update, controller mode, reproduction steps and relevant log lines. Remove personal information before posting. [Open an issue](https://github.com/heltindev/GHLControllerForXbox360/issues/new).
</details>

## Release and validation

The current public release is **[v1.0.0](https://github.com/heltindev/GHLControllerForXbox360/releases/latest)**. Host regression tests and real Xbox 360 SDK compilation passed; the latest binary's physical-console confirmation has not been recorded.

## License & credits

Developed by **@heltonleiras** ([heltindev](https://github.com/heltindev)). Source licensed under [GPL-3.0](LICENSE). Official downloads are free; the GPL permits redistribution, including commercial redistribution, subject to its terms.

This unofficial project is not affiliated with Microsoft, Activision or the game's developers. Xbox and Guitar Hero Live trademarks belong to their respective owners.

<div align="center">

**Enjoy the music. Keep homebrew open.**

[Download](https://github.com/heltindev/GHLControllerForXbox360/releases/latest) · [Report a bug](https://github.com/heltindev/GHLControllerForXbox360/issues) · [Developer guide](Visual%20Studio%202010/README.md)

</div>
