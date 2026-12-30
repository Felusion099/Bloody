@echo off
setlocal
cd /d "%~dp0"
if not defined VSCMD_VER call "%ProgramFiles%\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if not defined CEF_SDK set "CEF_SDK=%CD%\..\..\..\work\cef"
if not exist "%TEMP%\blo-build" mkdir "%TEMP%\blo-build"
set "obj=%TEMP%\blo-build"
set flags=/nologo /std:c++20 /MT /O2 /EHsc /utf-8 /DUNICODE /D_UNICODE /D_WIN32_WINNT=0x0A00 /DCEF_API_VERSION=15000
if "%1"=="app" goto app
cl %flags% gallery.cpp /Fo"%obj%\gallery.obj" /Fe"..\Gallery.exe" /link /SUBSYSTEM:WINDOWS blo.lib
if errorlevel 1 exit /b 1
if "%1"=="gallery" exit /b 0
:app
cl %flags% /I"%CEF_SDK%" /LD browser.cpp /Fo"%obj%\browser.obj" /Fe"..\Bloody.dll" /link /IMPLIB:"%obj%\Bloody.lib" blo.lib "%CEF_SDK%\Release\libcef.lib" delayimp.lib /DELAYLOAD:libcef.dll /DYNAMICBASE /NXCOMPAT /guard:cf
