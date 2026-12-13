@echo off
cd /d "%~dp0"
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0Restaurar-Visual-Anterior.ps1"
if errorlevel 1 pause
