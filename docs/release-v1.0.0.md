# GHLController R5 Stable — v1.0.0

First public stable release of GHLController for Xbox 360, refreshed in place with three-language session setup.

## What's included
- Standard gamepad support with the six-fret Guitar Hero Live layout.
- Auto Strum, Manual Strum and Original Guitar modes.
- English (default), Brazilian Portuguese and Spanish configuration panels.
- Language choice and free-project notice appear at every game launch; selections last only for the current game session.
- Last main-panel option: Change language (Alterar idioma / Cambiar idioma), opening the three-language picker directly. Auto / Manual opens the mode submenu; Original guitar stays on the main panel.
- English startup notification and Y + B options shortcut.
- Game menus: D-pad up/down to navigate, LB to select, B to go back.
- Open-source C++ project for Visual Studio 2010, under GPL-3.0.

## Installation
Download **GHLController.xex**, copy it to the internal HDD, select it in a free DashLaunch plugin slot, save launch.ini, and reboot. See the [illustrated installation guide](https://github.com/heltindev/GHLControllerForXbox360#installation--step-by-step).

Supported profiles: Title ID 41560920, Media ID 7B22125D, base version 6 and TU7 (0x706). RGH/JTAG only. Offline/local play recommended. The owner designated R5 stable after console testing; the updated session-language build passed PC tests and Retail XEX validation; physical-console testing of the new flow is pending.

SHA-256: `e4fbf8fc0f9409152280dd6eb8f84e85181520d5026d409c6d006daf60693332`

Developed by **@heltonleiras**. Official downloads are completely free. If you paid for this plugin, we recommend requesting a refund from the seller.

## Language panel hotfix (LANG FIX)

The current XEX has the visible title **GHLController R5 - LANG FIX**. Its compact three-button panel ends with Change language / Alterar idioma / Cambiar idioma. Replace the XEX in the exact active DashLaunch slot, save if its path changes, and fully power-cycle the console (returning to the dashboard alone does not reload a resident plugin). Avoid loading duplicate copies. Diagnostic logs are now written to `Hdd1:\Plugin\GHLController\log.txt` (Hdd: in DashLaunch). No game or system cache is cleared. The hotfix passed host tests and Retail-format validation; physical-console confirmation is pending.
