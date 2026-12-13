@echo off
cd /d "%~dp0"
python "%~dp0gm-painel\tools\preparar_icones.py"
if errorlevel 1 echo Nao foi possivel preparar as imagens. O painel funciona com simbolos de categoria.
pause
