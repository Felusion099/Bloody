param([ValidatePattern('^v\d{1,6}\.\d{1,6}\.\d{1,6}(-alpha\.\d{1,6})?$')][string]$Tag='v0.1.0-alpha.1',[string]$Compiler='.\work\inno\ISCC.exe')
$ErrorActionPreference='Stop'
Push-Location "$PSScriptRoot\.."
try {
    New-Item -ItemType Directory -Force work | Out-Null
    '[assembly:System.Reflection.AssemblyInformationalVersion("'+$Tag+'")]' | Set-Content work\version.cs -Encoding ASCII
    & "$env:windir\Microsoft.NET\Framework64\v4.0.30319\csc.exe" /nologo /target:winexe /platform:x64 /optimize+ /win32icon:outputs\Bloody-Alpha\assets\bloody.ico /r:System.Web.Extensions.dll /out:work\BloodyUpdates.exe installer\Updates.cs work\version.cs
    if ($LASTEXITCODE) {throw 'Updater compile failed'}
    $test=Start-Process .\work\BloodyUpdates.exe -WindowStyle Hidden -ArgumentList '--self-test' -Wait -PassThru
    if ($test.ExitCode) {throw 'Version checks failed'}
    & $Compiler /Qp "/DTag=$Tag" installer\Bloody.iss
    if ($LASTEXITCODE) {throw 'Installer compile failed'}
} finally {Pop-Location}
