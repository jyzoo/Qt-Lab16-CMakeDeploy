@echo off
setlocal
cd /d "%~dp0\.."
if exist env.bat call env.bat
set "BUILD_DIR=build\release"
set "DIST_DIR=dist\windows"
if not exist "%BUILD_DIR%\DeployDemo.exe" (
  echo Release executable not found: %BUILD_DIR%\DeployDemo.exe
  echo Build the project first using the README instructions.
  exit /b 1
)
if exist "%DIST_DIR%" rmdir /s /q "%DIST_DIR%"
mkdir "%DIST_DIR%" || exit /b 1
copy /y "%BUILD_DIR%\DeployDemo.exe" "%DIST_DIR%\" >nul || exit /b 1
where windeployqt >nul 2>nul || (echo windeployqt not found in PATH. Call env.bat first.& exit /b 1)
windeployqt --release --compiler-runtime --dir "%DIST_DIR%" "%DIST_DIR%\DeployDemo.exe"
if errorlevel 1 (
  echo windeployqt failed.
  exit /b 1
)
copy /y "packaging\qt-windows.conf" "%DIST_DIR%\qt.conf" >nul || exit /b 1
echo Windows distribution prepared at %DIST_DIR%
echo Run %DIST_DIR%\DeployDemo.exe and inspect the self-diagnostic report.
endlocal
