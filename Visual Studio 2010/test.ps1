$ErrorActionPreference='Stop'
Push-Location $PSScriptRoot
$savedPath=$env:PATH
try {
    $vc='C:\Program Files (x86)\Microsoft Visual Studio 10.0\VC'
    $env:PATH='C:\Program Files (x86)\Microsoft Visual Studio 10.0\Common7\IDE;'+$env:PATH
    New-Item -ItemType Directory -Force build | Out-Null
    & "$vc\bin\cl.exe" /nologo /W4 /Od /MT /EHsc "/I$vc\include" /Fobuild/adapter_tests.obj /Febuild/adapter_tests.exe adapter_tests.cpp /link "/LIBPATH:$vc\lib" '/LIBPATH:C:\Program Files (x86)\Microsoft SDKs\Windows\v7.0A\Lib'
    if($LASTEXITCODE){throw 'Host test compilation failed'}
    & .\build\adapter_tests.exe | Tee-Object -LiteralPath build/test-results.txt
    if($LASTEXITCODE){throw 'Input tests failed'}
} finally { $env:PATH=$savedPath;Pop-Location }
