; Inno Setup script. Build the app, then fill ..\dist with orbit.exe + SDL2.dll + windeployqt output.
#define AppName "Orbit"
#define AppVersion "0.1.0"

[Setup]
AppId={{B4A1E8C2-6B7E-4C1B-9E55-0A6F0F5A1D10}
AppName={#AppName}
AppVersion={#AppVersion}
DefaultDirName={autopf}\{#AppName}
DefaultGroupName={#AppName}
OutputDir=..\dist-installer
OutputBaseFilename=Orbit-Setup-{#AppVersion}
Compression=lzma2
SolidCompression=yes
ArchitecturesInstallIn64BitMode=x64compatible

[Files]
Source: "..\dist\*"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion

[Icons]
Name: "{group}\{#AppName}"; Filename: "{app}\orbit.exe"
Name: "{autodesktop}\{#AppName}"; Filename: "{app}\orbit.exe"

[Run]
Filename: "{app}\orbit.exe"; Description: "Launch Orbit"; Flags: nowait postinstall skipifsilent
