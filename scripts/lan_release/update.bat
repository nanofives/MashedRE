@echo off
rem Mashed RE: download the latest build from the mini-server into THIS folder (only changed files).
rem First time: put update.bat in an empty folder and run it; it fetches mashed_update.ps1 and the game.
if not exist "%~dp0mashed_update.ps1" (
  echo Fetching mashed_update.ps1 from the mini-server ...
  powershell -NoProfile -ExecutionPolicy Bypass -Command "foreach ($h in 'mariano-server2.local','192.168.68.117','mariano-server.local') { try { Invoke-WebRequest -UseBasicParsing -TimeoutSec 30 -Uri ('http://' + $h + ':8088/mashed/mashed_update.ps1') -OutFile '%~dp0mashed_update.ps1' -ErrorAction Stop; break } catch { Write-Host ('  ' + $h + ' did not answer') } }"
)
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0mashed_update.ps1" -InstallRoot "%~dp0." %*
pause
