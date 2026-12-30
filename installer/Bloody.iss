[Setup]
AppId=Felusion099.Bloody
AppName=Bloody
AppVersion={#Tag}
AppPublisher=Felusion099
AppPublisherURL=https://github.com/Felusion099/Bloody
AppUpdatesURL=https://github.com/Felusion099/Bloody/releases
DefaultDirName={localappdata}\Programs\Bloody
PrivilegesRequired=lowest
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
MinVersion=10.0
SetupIconFile=..\outputs\Bloody-Alpha\assets\bloody.ico
UninstallDisplayIcon={app}\Bloody.exe
OutputDir=..\outputs
OutputBaseFilename=Bloody-Setup-{#Tag}-windows-x64
Compression=lzma2/fast
SolidCompression=yes
WizardStyle=modern
CloseApplications=no
RestartApplications=no
DisableProgramGroupPage=yes
[Tasks]
Name: desktopicon; Description: "Create a desktop shortcut"; Flags: unchecked
[Files]
Source: "..\outputs\Bloody-Alpha\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs
Source: "..\work\BloodyUpdates.exe"; DestDir: "{app}"; Flags: ignoreversion
[Icons]
Name: "{userprograms}\Bloody\Bloody"; Filename: "{app}\Bloody.exe"; AppUserModelID: "Bloody.BLO.Alpha"
Name: "{userprograms}\Bloody\Check for Bloody updates"; Filename: "{app}\BloodyUpdates.exe"
Name: "{userdesktop}\Bloody"; Filename: "{app}\Bloody.exe"; Tasks: desktopicon; AppUserModelID: "Bloody.BLO.Alpha"
[Run]
Filename: "{app}\Bloody.exe"; Description: "Launch Bloody"; Flags: nowait postinstall skipifsilent
[Code]
function IsProcessorFeaturePresent(Feature: Cardinal): Boolean;
  external 'IsProcessorFeaturePresent@kernel32.dll stdcall';
function InitializeSetup(): Boolean;
begin
  Result := IsProcessorFeaturePresent(40);
  if not Result then SuppressibleMsgBox('Bloody requires an AVX2-capable CPU and a compatible Windows version.', mbError, MB_OK, IDOK);
end;
function PrepareToInstall(var NeedsRestart: Boolean): String;
var
  Path: String;
  Stream: TFileStream;
begin
  Result := '';
  Path := ExpandConstant('{app}\Bloody.dll');
  if FileExists(Path) then begin
    try
      Stream := TFileStream.Create(Path, fmOpenReadWrite or fmShareExclusive);
      Stream.Free;
    except
      Result := 'Save your work and close Bloody before upgrading.';
    end;
  end;
end;
