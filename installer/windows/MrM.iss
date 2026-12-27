; Instalador do Mr. M para Windows (Inno Setup 6)
; Compilado pelo GitHub Actions: ISCC /DSourceDir=<pasta com o build> MrM.iss
; Espera em SourceDir: "Mr. M.vst3" (pasta) e "Mr. M.exe" (standalone).

#ifndef SourceDir
  #define SourceDir "..\..\dist"
#endif
#ifndef AppVersion
  #define AppVersion "0.7.0"
#endif

[Setup]
AppId={{8F3A2C41-6B7D-4E2A-9C51-4D2E7A1B0F33}
AppName=Mr. M
AppVersion={#AppVersion}
AppPublisher=Yaguareté Audio
DefaultDirName={autopf}\Mr. M
DefaultGroupName=Mr. M
DisableProgramGroupPage=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
OutputDir=.
OutputBaseFilename=Mr-M-Windows-Installer
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
UninstallDisplayName=Mr. M {#AppVersion}
; Icone final commitado no repo (ciclo 5); nao gerado no CI.
SetupIconFile=..\..\build\assets\icon\mr-m.ico
UninstallDisplayIcon={app}\mr-m.ico

[Languages]
Name: "brazilianportuguese"; MessagesFile: "compiler:Languages\BrazilianPortuguese.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Criar atalho do standalone na área de trabalho"; GroupDescription: "Atalhos:"; Flags: unchecked

[Files]
; Plugin VST3 na pasta comum de VST3 do Windows
Source: "{#SourceDir}\Mr. M.vst3\*"; DestDir: "{commoncf}\VST3\Mr. M.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion
; Standalone
Source: "{#SourceDir}\Mr. M.exe"; DestDir: "{app}"; Flags: ignoreversion
; .ico multi-tamanho (rendicoes distintas 16-256) p/ atalhos/desinstalador
Source: "..\..\build\assets\icon\mr-m.ico"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\Mr. M (standalone)"; Filename: "{app}\Mr. M.exe"; IconFilename: "{app}\mr-m.ico"
Name: "{autodesktop}\Mr. M"; Filename: "{app}\Mr. M.exe"; IconFilename: "{app}\mr-m.ico"; Tasks: desktopicon

[Run]
Filename: "{app}\Mr. M.exe"; Description: "Abrir o Mr. M standalone agora"; Flags: nowait postinstall skipifsilent unchecked
