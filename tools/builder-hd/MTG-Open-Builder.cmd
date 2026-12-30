@echo off
setlocal EnableExtensions DisableDelayedExpansion

if not exist "%~dp0MTG-Player.exe" goto missing_player
if not exist "%~dp0recompdata\Imported Game\game.mtgdisc" goto missing_import
if not exist "%~dp0recompdata\Imported Game\game.mtgdisc.inventory.json" goto missing_import
if not exist "%~dp0recompdata\launcher-ready.txt" goto missing_build

set "MTG_PORTABLE_TEST_PROFILE=%~dp0recompdata"
start "" /D "%~dp0." "%~dp0MTG-Player.exe"
if errorlevel 1 goto launch_failed
exit /b 0

:missing_player
echo Put MTG-Open-Builder.cmd in the RecompLauncher game folder beside MTG-Player.exe.
goto failure
:missing_import
echo The local game import is missing. Make sure this file is beside the game's existing recompdata folder.
goto failure
:missing_build
echo The existing game setup has not finished. Open the game once through RecompLauncher, then retry.
goto failure
:launch_failed
echo Windows could not open MTG-Player.exe. Open the game folder and check that the file is accessible.
:failure
echo(
pause
exit /b 1
