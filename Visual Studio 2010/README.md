# Visual Studio 2010 — developer workspace

This folder contains the complete project-owned C++ source and build configuration for GHLController. It does not include proprietary SDKs or third-party executables.

## Prerequisites

- Windows with Visual Studio 2010 and the C++ compiler installed (including Windows SDK 7.0A for host tests).
- A legitimately obtained Xbox 360 SDK with its PowerPC compiler and libraries.
- Python 3 available as `python` on PATH.
- PowerShell 3 or newer.
- A separately obtained XexTool executable.

## Build in Visual Studio

1. Clone the repository or download and extract the source ZIP.
2. Set the environment variables `XDK_ROOT` (SDK installation directory) and `XEXTOOL` (full path to XexTool.exe) using Windows Environment Variables. Restart Visual Studio after changing them.
3. Open **GHLController.sln** using Visual Studio 2010.
4. Select **Release | Win32**. This is a Makefile project; the build script invokes the Xbox 360 PowerPC toolchain, not a Windows target.
5. Choose **Build > Build Solution** (F7). Review the output and ensure the Retail-format inspection passes.
6. Find the generated plugin in `Release\GHLController.xex`.

## Build from PowerShell

Open a PowerShell window in this folder. Substitute your own installation paths:

```powershell
$env:XDK_ROOT = 'C:\path\to\Xbox 360 SDK'
$env:XEXTOOL = 'C:\path\to\XexTool.exe'
.\test.ps1
.\build.ps1
```

If a downloaded script is blocked by RemoteSigned, inspect its contents and use a trusted local checkout or follow your organization's script-signing policy. Do not disable system-wide security settings.

The build script compiles and links the module, converts it to Retail format, validates its headers and prints the SHA-256 digest. Generated files stay under build/ and Release/.

## Edit the plugin

| File | Change here |
| --- | --- |
| plugin.cpp | Native hooks, dialog lifecycle, storage and notification |
| input_adapter.h | Controller translation, fret mapping and strumming |
| panel_text.h | Button labels, tutorial and translations |
| panel_setup.h | Language and onboarding state |
| native_profiles.h | Game-specific signatures and supported profiles |
| adapter_tests.cpp | Regression coverage |
| plugin.xml | XEX module configuration |

Run test.ps1 after editing. Optional native fixture checks use ../native/default.exe and ../console/tu7-text.bin if locally supplied. They are not distributed; missing fixtures are explicitly skipped.

Deploy only the resulting XEX to your own RGH/JTAG console, replacing the exact active plugin path after backing up your known-working copy. Fully power-cycle the console. Host tests and format inspection do not replace physical-console testing.

Source licensed under [GPL-3.0](../LICENSE). Return to the [main guide](../README.md).
