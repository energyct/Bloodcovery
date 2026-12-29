; Bloodcovery Windows x64 Multi-Language Installer (Inno Setup 6)
; Compiles dist\Bloodcovery-Setup-x64.exe and seeds %APPDATA%\Bloodcovery\settings.json
; with the language selected by the user during setup.

[Setup]
AppId={{9B7E42B1-7D24-4A6A-9E3A-6D8C0B4E1A22}
AppName=Bloodcovery
AppVersion=0.2.0
AppVerName=Bloodcovery 0.2.0
AppPublisher=Bloodcovery Project
AppPublisherURL=https://github.com/energyct/Bloodcovery
AppSupportURL=https://github.com/energyct/Bloodcovery/issues
AppUpdatesURL=https://github.com/energyct/Bloodcovery/releases
DefaultDirName={autopf}\Bloodcovery
DefaultGroupName=Bloodcovery
AllowNoIcons=yes
LicenseFile=..\LICENSE
OutputDir=..\dist
OutputBaseFilename=Bloodcovery-Setup-x64
SetupIconFile=..\assets\bloodcovery.ico
UninstallDisplayIcon={app}\Bloodcovery.exe
Compression=lzma2/max
SolidCompression=yes
WizardStyle=modern
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
ShowLanguageDialog=yes
UsePreviousLanguage=yes

[Languages]
Name: "en"; MessagesFile: "compiler:Default.isl"
Name: "es"; MessagesFile: "compiler:Languages\Spanish.isl"
Name: "fr"; MessagesFile: "compiler:Languages\French.isl"
Name: "de"; MessagesFile: "compiler:Languages\German.isl"
Name: "it"; MessagesFile: "compiler:Languages\Italian.isl"
Name: "pt"; MessagesFile: "compiler:Languages\Portuguese.isl"
Name: "ru"; MessagesFile: "compiler:Languages\Russian.isl"
Name: "tr"; MessagesFile: "compiler:Languages\Turkish.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
Source: "..\dist\Bloodcovery-windows-x64.exe"; DestDir: "{app}"; DestName: "Bloodcovery.exe"; Flags: ignoreversion

[Icons]
Name: "{group}\Bloodcovery"; Filename: "{app}\Bloodcovery.exe"
Name: "{autodesktop}\Bloodcovery"; Filename: "{app}\Bloodcovery.exe"; Tasks: desktopicon

[Run]
Filename: "{app}\Bloodcovery.exe"; Description: "{cm:LaunchProgram,Bloodcovery}"; Flags: nowait postinstall skipifsilent

[Code]
procedure CurStepChanged(CurStep: TSetupStep);
var
  CfgDir: string;
  CfgFile: string;
  LangCode: string;
  Payload: string;
begin
  if CurStep = ssPostInstall then
  begin
    LangCode := ActiveLanguage;
    CfgDir := ExpandConstant('{userappdata}\Bloodcovery');
    if ForceDirectories(CfgDir) then
    begin
      CfgFile := CfgDir + '\settings.json';
      Payload := '{"language":"' + LangCode + '"}';
      SaveStringToFile(CfgFile, Payload, False);
    end;
  end;
end;
