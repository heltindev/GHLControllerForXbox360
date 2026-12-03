# GHLController R5 - v1.0.0

The existing release has been refreshed with the simplified two-button panel.

## What's included

- Six-fret gamepad mapping for Guitar Hero Live on Xbox 360.
- Two separate buttons: Controller + Auto Strum and Controller + Manual Strum.
- English (default), Brazilian Portuguese and Spanish setup at every new game session, followed by the free-project notice.
- Clear, grouped controller instructions and developer credit in each language.
- Y+B opens the panel; B cancels without changing the selected mode.
- Original R5 panel title and English startup notification restored.
- Physical guitars pass through; no disable or language-change button in the main panel.
- Legacy panel-state cleanup limited to six known files. Diagnostic log: `Hdd1:\Plugin\GHLController\log.txt`.
- Open-source Visual Studio 2010 project, GPL-3.0.

## Installation and updates

Download **GHLController.xex** and copy it to `Hdd1:\Plugin\GHLController.xex` (or the exact existing DashLaunch plugin path). Save launch.ini if the path changes and fully power-cycle the console. See the [illustrated installation guide](https://github.com/heltindev/GHLControllerForXbox360#installation--step-by-step).

To verify the update, check for two separate mode buttons or `plugin_started_r6_two_buttons` in the log.

Supported profiles: Title ID 41560920, Media ID 7B22125D, base version 6 and TU7 (0x706). RGH/JTAG only; offline/local play recommended. Host tests and the real SDK build passed, including Retail-format inspection. Physical-console validation of the new panel is pending.

SHA-256: `74a5da639be69ff313838d0ad1dde4878777f1045d8831cdcd6e9127d69dbc41`

Developed by **@heltonleiras**. Official downloads are free. If you paid for this plugin, we recommend requesting a refund from the seller.
