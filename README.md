# GHLController for Xbox 360

**Play Guitar Hero Live with a regular Xbox 360 controller — no guitar required.**

[Download the latest release](https://github.com/heltindev/GHLControllerForXbox360/releases/latest) · [Report an issue](https://github.com/heltindev/GHLControllerForXbox360/issues) · [Build from source](#building-from-source)

Developed by **@heltonleiras** ([GitHub: heltindev](https://github.com/heltindev)). This is a free, unofficial, community-made homebrew plugin. If you paid someone for this plugin, we recommend requesting a refund from the seller.

## Features

- Six-fret mapping for a standard Xbox 360 gamepad.
- Auto Strum and Manual Strum modes.
- Original guitar mode to disable controller emulation.
- Native configuration panel in **English (default)**, **Brazilian Portuguese**, and **Spanish**.
- Language and free-project acknowledgement are session-only. Both screens appear on each new game launch; change language at any time via the panel.
- Startup notification in English and **Y + B** shortcut to reopen the panel.
- Open source under [GPL-3.0](LICENSE).

## Requirements

- An Xbox 360 with RGH/JTAG and working DashLaunch.
- A standard Xbox 360 controller.
- Your own copy of Guitar Hero Live for Xbox 360.
- Internal HDD (recommended for the documented installation and log output).
- Supported game profiles: Title ID `41560920`, Media ID `7B22125D`, base version 6 or TU7 (execution version `0x706`). Other media IDs or updates are not supported by this build.

This plugin is not for an unmodified retail console, Xbox One, PlayStation or PC. Intended for offline/local play; Xbox Live compatibility is not claimed.

## Installation — step by step

1. Open the [latest release](https://github.com/heltindev/GHLControllerForXbox360/releases/latest) and download **GHLController.xex** under Assets. Do not download the source ZIP unless you want to build it.
2. Copy the XEX to a USB drive, or use your existing FTP/file transfer method.
3. On the Xbox, open Aurora or another file manager. Create a folder named `Plugin` on the internal hard drive if needed.
4. Copy the file into `Hdd:\Plugin\GHLController.xex`. The drive may be shown as Hdd1 in your file manager.
5. Open **DashLaunch**. Back up your current launch.ini before making changes.
6. Expand **Plugins**, highlight a free slot (plugin1 through plugin5), and press A to browse. Select the XEX you just copied. Do not replace an existing plugin that you need, and do not load two GHLController versions at once.
7. Press RB to reach the save/load page, highlight the device that contains the active launch.ini, and press X to save. Check the on-screen button legend; do not merely exit without saving.
8. Restart the console completely. Launch Guitar Hero Live normally.
9. Each time you enter Guitar Hero Live, choose English, Brazilian Portuguese or Spanish, acknowledge the free-project notice, then choose the controller mode. Reopening the panel in the same game session skips completed setup.

![Illustrated DashLaunch installation flow](docs/install.svg)

## How to play

![Xbox 360 controller mapping and Y+B shortcut](docs/controller.svg)

| Guitar fret | Left | Middle | Right |
| --- | --- | --- | --- |
| Black (top) | LB | RB | X |
| White (bottom) | LT | RT | A |

| Action | Controller input |
| --- | --- |
| Strum / open notes | D-pad up or down |
| Hero Power | Y |
| Whammy | Right stick (vertical) |
| Start / pause | START |
| Navigate in game menus | D-pad up/down |
| Select in game menus | LB |
| Go back in game menus | B |
| Open plugin options | Press Y and B together |

The game-menu controls above reflect the owner's physical-console testing; they are distinct from the Xbox system dialog, which uses its normal A/B controls.

### Controller modes

- **Controller + Auto Strum:** pressing a new fret generates an automatic strum. Release and press again for repeated notes. Use the D-pad for manual strums/open notes.
- **Controller + Manual Strum:** hold the required fret(s), then press D-pad up or down to strum.
- **Original guitar:** select it directly in the main panel to turn off gamepad emulation for the selected player.

### Open the panel again

Press **Y + B simultaneously** while Guitar Hero Live is running. Release both buttons before opening the panel again. Select a mode and close the system dialog normally. The English startup notification requests the same shortcut.

### Change language during play

Open the panel with Y+B and select the last button, **Change language** (Alterar idioma / Cambiar idioma). The three languages appear immediately: English, Brazilian Portuguese and Spanish. The main panel reopens in that language. The native dialog allows only three buttons, so the first button, Auto / Manual, opens a submenu with Auto Strum, Manual Strum and Back. Original guitar remains directly accessible from the main panel. Changing language does not change the active controller mode.


## Language panel hotfix (R6 IDIOMA)

The current XEX has the visible title **GHLController R6 - IDIOMA**. Its compact three-button panel ends with Change language / Alterar idioma / Cambiar idioma. Replace the XEX in the exact active DashLaunch slot, save if its path changes, and fully power-cycle the console (returning to the dashboard alone does not reload a resident plugin). Avoid loading duplicate copies. Diagnostic logs are now written to `Hdd1:\Plugin\GHLController\log.txt` (Hdd: in DashLaunch). No game or system cache is cleared. R6 uses shared, tested panel labels and an explicit three-button layout in all three languages. It removes only six legacy panel-state files (panel-v1.cfg and panel-v1.tmp in the old GuitarHeroLive directory, Plugin/GHLController and Plugin). The SDK build and host tests passed; physical-console confirmation is pending.

## Troubleshooting and uninstalling

- **Nothing happens:** check the XEX path, free plugin slot, active launch.ini, full reboot, and supported game media/version. Check that the controller is connected.
- **Controls do not work:** open the panel with Y+B and select an emulation mode; release the buttons before playing. The original guitar mode intentionally disables the adapter.
- **Reset language/setup:** exit the game and launch it again. Language is kept in RAM for the current game session. Obsolete panel-v1.cfg and panel-v1.tmp files created by earlier builds are removed automatically at plugin startup; other console caches are untouched.
- **Remove the plugin:** clear its slot in DashLaunch, save launch.ini, and reboot. Then delete the XEX if desired. Do not unload the resident module while the game is running.
- **Boot issue:** use your established DashLaunch plugin recovery method or restore the backed-up launch.ini. Seek experienced help if you cannot reach the dashboard.
- **Report a bug:** provide the game Title ID, Media ID, TU, controller mode, reproduction steps and relevant lines from `Hdd:\Plugin\GHLController\log.txt`. Remove any personal data before posting.

## Building from source

Open [GHLController.sln](controller/GHLController.sln) in **Visual Studio 2010**. It is a Makefile/NMake project that invokes the Xbox 360 cross-compiler through PowerShell.

Prerequisites: a legitimately obtained Xbox 360 SDK (XDK), VS2010 C++ tools, Python 3, PowerShell, and a separately obtained XexTool. No SDK binaries, proprietary game files, console dumps or third-party tools are included.

Set `XDK_ROOT` and `XEXTOOL` to your local SDK directory and XexTool executable before opening Visual Studio. Select Release | Win32 and Build Solution; Win32 is the IDE project configuration, while the script targets Xbox 360 PowerPC. Alternatively, run from `controller`:

```powershell
.\build.ps1 -Xdk "C:\path\to\Xbox 360 SDK" -XexTool "C:\path\to\XexTool.exe"
.\test.ps1
```

The validated Retail-format XEX is generated at `controller/Release/GHLController.xex`. Host logic tests run without game binaries. Optional native fixture checks require locally supplied fixtures; these are not distributed.

## Release status

R6 IDIOMA refreshes the first public release (v1.0.0), designated stable by the project owner after console testing of the preceding R5 behavior. The v1.0.0 language/session refresh passed PC regression tests, Visual Studio 2010 project build and Retail-format inspection; the updated binary still needs physical-console validation. Compatibility is limited to the verified profiles listed above.

## License and disclaimer

The project source is licensed under GPL-3.0. The official download is free of charge. GPL-3.0 permits redistribution, including commercial redistribution, subject to its terms. Guitar Hero Live, Xbox and related trademarks belong to their respective owners. This project is not affiliated with Microsoft, Activision or the game's developers. Use at your own risk and keep a backup of your console configuration.
