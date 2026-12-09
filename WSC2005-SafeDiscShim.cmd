@echo off
setlocal
set "__COMPAT_LAYER=RedirectDrvMgt %__COMPAT_LAYER%"
if not exist "%~dp0wsc2005.exe" (
  echo Copy this CMD file beside wsc2005.exe in the World Snooker Championship 2005 installation folder.
  pause
  exit /b 1
)
pushd "%~dp0" || exit /b 1
start "" /wait "%~dp0wsc2005.exe" %*
popd
endlocal
