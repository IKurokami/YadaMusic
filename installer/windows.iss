#define Product "YadaMusic " + Edition
[Setup]
#ifdef Sandbox
AppId=YadaMusic.Sandbox.{#Edition}
#else
AppId=YadaMusic.Windows.{#Edition}
#endif
AppName={#Product}
AppVersion={#Version}
AppPublisher=YadaMusic
AppPublisherURL=https://github.com/IKurokami/YadaMusic
VersionInfoVersion={#Version}
DefaultDirName={localappdata}\Programs\YadaMusic\{#Edition}
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
DisableDirPage=yes
DisableProgramGroupPage=yes
AllowNoIcons=yes
WizardStyle=modern
SetupIconFile=..\assets\YadaMusic.ico
UninstallDisplayIcon={app}\YadaLauncher.exe
UninstallDisplayName={#Product}
OutputDir={#Output}
OutputBaseFilename=YadaMusic-{#Edition}-{#Version}-Setup
Compression=lzma2/fast
SolidCompression=yes
RestartApplications=no
#ifdef Sandbox
CreateUninstallRegKey=no
#endif

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; Flags: unchecked

[Files]
Source: "{#Launcher}"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#Payload}\*"; DestDir: "{app}\versions\{#Version}"; Flags: ignoreversion recursesubdirs
Source: "{#Work}\edition.txt"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#Work}\active.txt"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
#ifndef Sandbox
Name: "{userprograms}\{#Product}"; Filename: "{app}\YadaLauncher.exe"; WorkingDir: "{app}"; AppUserModelID: "YadaMusic.Windows.{#Edition}"
Name: "{userdesktop}\{#Product}"; Filename: "{app}\YadaLauncher.exe"; WorkingDir: "{app}"; Tasks: desktopicon; AppUserModelID: "YadaMusic.Windows.{#Edition}"
#endif

[Run]
Filename: "{app}\YadaLauncher.exe"; Description: "Launch {#Product}"; Flags: postinstall nowait skipifsilent

[UninstallDelete]
Type: files; Name: "{app}\updates.off"
Type: files; Name: "{app}\previous.txt"
Type: files; Name: "{app}\checked"
Type: files; Name: "{app}\active.txt.tmp"
Type: filesandordirs; Name: "{app}\versions"

[Code]
var
  Gate: TFileStream;

function LockUpdates(): Boolean;
begin
  Result := False;
  if not FileExists(ExpandConstant('{app}\YadaLauncher.exe')) then begin
    Result := True;
    exit;
  end;
  try
    Gate := TFileStream.Create(ExpandConstant('{app}\update.lock'), fmCreate);
    Result := True;
  except
    Result := False;
  end;
end;

procedure UnlockUpdates();
begin
  if Gate <> nil then begin
    Gate.Free;
    Gate := nil;
    DeleteFile(ExpandConstant('{app}\update.lock'));
  end;
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
var
  Value: AnsiString;
  Latest, Incoming: Int64;
begin
  Result := '';
  if DirExists(ExpandConstant('{app}\versions')) and
    (not LoadStringFromFile(ExpandConstant('{app}\edition.txt'), Value) or (Value <> '{#Edition}')) then begin
    Result := 'This folder already contains another installation.';
    exit;
  end;
  if not LockUpdates() then begin
    Result := 'An update is in progress. Try again after it finishes.';
    exit;
  end;
  if LoadStringFromFile(ExpandConstant('{app}\active.txt'), Value) and
    StrToVersion(String(Value), Latest) and StrToVersion('{#Version}', Incoming) and
    (ComparePackedVersion(Latest, Incoming) > 0) then begin
    UnlockUpdates();
    Result := 'A newer version is already installed.';
  end;
end;

procedure DeinitializeSetup();
begin
  UnlockUpdates();
end;

function InitializeUninstall(): Boolean;
begin
  Result := LockUpdates();
  if not Result then MsgBox('An update is in progress. Please try again later.', mbError, MB_OK);
end;

procedure DeinitializeUninstall();
begin
  UnlockUpdates();
  RemoveDir(ExpandConstant('{app}'));
end;
