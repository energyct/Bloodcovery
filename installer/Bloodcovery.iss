; Bloodcovery Windows x64 Multi-Language Installer (Inno Setup 6)
; Compiles dist\Bloodcovery-Setup-x64.exe and seeds %APPDATA%\Bloodcovery\settings.json
; with the language selected by the user during setup.

[Setup]
AppId={{9B7E42B1-7D24-4A6A-9E3A-6D8C0B4E1A22}
AppName=Bloodcovery
AppVersion=0.2.1
AppVerName=Bloodcovery 0.2.1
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
Name: "pt"; MessagesFile: "compiler:Languages\BrazilianPortuguese.isl"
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
    CfgDir := ExpandConstant('{userappdata}\Bloodcovery');
    CfgFile := CfgDir + '\settings.json';
    if not FileExists(CfgFile) then
    begin
      case ActiveLanguage of
        'en', 'es', 'fr', 'de', 'it', 'pt', 'ru', 'tr': LangCode := ActiveLanguage;
      else
        LangCode := 'en';
      end;
      if ForceDirectories(CfgDir) then
      begin
        Payload := '{"language":"' + LangCode + '"}';
        if not SaveStringToUTF8File(CfgFile, Payload, False) then
          Log('WARNING: Failed to write ' + CfgFile);
      end
      else
        Log('WARNING: Failed to create directory ' + CfgDir);
    end;
  end;
end;
