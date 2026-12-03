# GHLController R5 - v1.0.0

Play Guitar Hero Live on an RGH/JTAG Xbox 360 using a regular Xbox 360 controller. The official plugin is completely free and open source.

## What's included

- **Standard controller support:** play without a dedicated guitar controller.
- **Six-fret mapping:** black frets (LB, RB, X) and white frets (LT, RT, A).
- **Auto Strum:** press a fret to generate a strum; release and press again for repeated notes.
- **Manual Strum:** hold the required frets and strum using D-pad up/down; the D-pad also handles open notes.
- **Hero Power and Whammy:** Y activates Hero Power; the right stick controls Whammy.
- **Game menu controls:** D-pad up/down to navigate, LB to select, B to go back, START to pause.
- **Native two-button configuration panel:** choose Auto Strum or Manual Strum directly.
- **Three languages:** English (default), Brazilian Portuguese and Spanish, selected when the game starts.
- **Session-based setup:** language selection and free-project notice appear on each new game session.
- **Quick access:** press Y + B simultaneously to reopen the panel; B cancels without changing the current mode.
- **Startup notification:** English notification with the Y + B shortcut.
- **Physical guitar passthrough:** genuine guitar controllers are not translated.
- **Safe, targeted cleanup:** only six known obsolete panel-state files are removed; no system or game cache is cleared.
- **Diagnostic logging:** `Hdd1:\Plugin\GHLController\log.txt`.
- **Open source:** C++ source, Visual Studio 2010 project, build scripts and regression tests under GPL-3.0.

Language selection is available at game startup, not in the main panel. To change language, exit and relaunch the game. To disable the plugin, clear its DashLaunch slot and fully restart.

## Installation and updates

1. Download **GHLController.xex** from Assets.
2. Copy it to `Hdd1:\Plugin\GHLController.xex` or the exact active DashLaunch plugin path.
3. Select it in a free DashLaunch slot if installing for the first time, and save launch.ini.
4. Fully power-cycle the console, then launch Guitar Hero Live.

[Illustrated installation and controller guide](https://github.com/heltindev/GHLControllerForXbox360#readme)

## Compatibility and validation

- RGH/JTAG Xbox 360; offline/local play recommended.
- Verified profiles: Title ID 41560920, Media ID 7B22125D, base version 6 and TU7 (0x706).
- PC regression tests, both local native fixtures, real Xbox 360 SDK compilation and Retail XEX inspection passed.
- Physical-console confirmation of the latest compilation has not been recorded.

Latest build: 2026-12-03, 18:33:05 (Brazil time). Verify the two mode buttons or the `plugin_started_r6_two_buttons` log event.

SHA-256: `06ff43d35bc03535b4f9e83569f79a2235ceaec0b5623df01ebd776293faccf2`

Developed by **@heltonleiras**. If you paid for this plugin, we recommend requesting a refund from the seller.
