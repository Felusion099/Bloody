# Arrange a source checkout in the same layout as the release.
$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    New-Item -ItemType Directory -Force -Path build/source/blood,build/assets | Out-Null
    Copy-Item *.blood build/source/blood
    Copy-Item *.hpp,*.cpp,*.inl,*.cmd,*.py,BUILD.md build/source
    Copy-Item sky.jpg,bloody.ico build/assets
    Copy-Item Blood-LICENSE.txt,BENCHMARKS.md build
    Copy-Item GUIDE.md build/README.md
    Write-Host 'Follow BUILD.md from build/source. Generate blo.h, blo.lib and blo.dll in step 2.'
} finally {
    Pop-Location
}
