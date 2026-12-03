param([string]$Xdk=$env:XDK_ROOT,[string]$XexTool=$env:XEXTOOL)
if(!$Xdk){$Xdk=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Xbox 360 SDK'}
if(!$XexTool){$cmd=Get-Command XexTool.exe -ErrorAction SilentlyContinue; if($cmd){$XexTool=$cmd.Source}}
if(!$XexTool){throw 'Set XEXTOOL or supply -XexTool to your locally installed XexTool.exe'}

$ErrorActionPreference='Stop'
Push-Location $PSScriptRoot
try {
    $bin=Join-Path $Xdk 'bin\win32'
    $inc=Join-Path $Xdk 'include\xbox'
    $lib=Join-Path $Xdk 'lib\xbox'
    New-Item -ItemType Directory -Force build,Release | Out-Null
    if(!(Test-Path -LiteralPath $XexTool)){throw 'Retail XEX converter not found'}
    & "$bin\cl.exe" /nologo /c /W4 /O2 /MT /GS- /D_XBOX /D_XBOX_VER=200 "/I$inc" /FA /Fabuild/plugin.asm /Fobuild/plugin.obj plugin.cpp
    if($LASTEXITCODE){throw 'Compilation failed'}
    & "$bin\link.exe" /nologo /DLL /ENTRY:_DllMainCRTStartup /MACHINE:PPCBE /SUBSYSTEM:XBOX /ALIGN:128,4096 /BASE:0x91E00000 /XEXCONFIG:plugin.xml /MAP:build/GHLController.map /OUT:build/GHLController.sdk.xex "/LIBPATH:$lib" build/plugin.obj xapilib.lib xboxkrnl.lib libcMT.lib
    if($LASTEXITCODE){throw 'Link failed'}
    # The SDK emits a Devkit-encrypted DLL. An RGH retail kernel cannot use that
    # artifact as the distributed DashLaunch plugin. Always normalize the output.
    & $XexTool -m r -e u -c u -o Release/GHLController.xex build/GHLController.sdk.xex
    if($LASTEXITCODE){throw 'Retail conversion failed'}
    $inspection=& $XexTool Release/GHLController.xex
    if($LASTEXITCODE -or !(($inspection -join "`n") -match '(?m)^  Retail\s*$')){throw 'Final module is not Retail'}
    $inspection | Set-Content -LiteralPath build/retail-inspection.txt -Encoding utf8
    python verify_retail.py Release/GHLController.xex
    if($LASTEXITCODE){throw 'Retail format validation failed'}
    & "$bin\imagexex.exe" /DUMP Release/GHLController.xex | Set-Content -LiteralPath build/sdk-inspection.txt -Encoding utf8
    if($LASTEXITCODE){throw 'Image inspection failed'}
    Get-FileHash -Algorithm SHA256 -LiteralPath Release/GHLController.xex
    Get-Item -LiteralPath Release/GHLController.xex | Select-Object FullName,Length
} finally { Pop-Location }
