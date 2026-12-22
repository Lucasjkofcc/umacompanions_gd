@echo off
chcp 65001 >nul
REM Instalador do Uma Companions (Geometry Dash) para Windows.
cd /d "%~dp0"
set "GAME=%~1"
if "%GAME%"=="" set "GAME=C:\Program Files (x86)\Steam\steamapps\common\Geometry Dash"
if not exist "%GAME%\GeometryDash.exe" set /p "GAME=Cole aqui a pasta do Geometry Dash e aperte Enter: "
if not exist "%GAME%\GeometryDash.exe" (
  echo Pasta invalida.
  pause
  exit /b 1
)
if not exist "%GAME%\Geode.dll" copy /Y "arquivos\*.*" "%GAME%\" >nul
if not exist "%GAME%\geode\mods" mkdir "%GAME%\geode\mods"
copy /Y "arquivos\geode\mods\lucas.umacompanions.geode" "%GAME%\geode\mods\" >nul
echo Instalado em: %GAME%
pause
