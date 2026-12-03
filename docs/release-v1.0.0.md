# GHLController R6 IDIOMA — v1.0.0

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

SHA-256: `ee08ce6e0fcd80e7a36eeca4359294873709a18b5e817367823e8c25e15aa949`

Developed by **@heltonleiras**. Official downloads are completely free. If you paid for this plugin, we recommend requesting a refund from the seller.

## Language panel hotfix (R6 IDIOMA)

The current XEX has the visible title **GHLController R6 - IDIOMA**. Its compact three-button panel ends with Change language / Alterar idioma / Cambiar idioma. Replace the XEX in the exact active DashLaunch slot, save if its path changes, and fully power-cycle the console (returning to the dashboard alone does not reload a resident plugin). Avoid loading duplicate copies. Diagnostic logs are now written to `Hdd1:\Plugin\GHLController\log.txt` (Hdd: in DashLaunch). No game or system cache is cleared. R6 uses shared, tested panel labels and an explicit three-button layout in all three languages. It removes only six legacy panel-state files (panel-v1.cfg and panel-v1.tmp in the old GuitarHeroLive directory, Plugin/GHLController and Plugin). The SDK build and host tests passed; physical-console confirmation is pending.
