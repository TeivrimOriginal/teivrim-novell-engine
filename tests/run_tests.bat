@echo off
setlocal EnableExtensions
cd /d "%~dp0.."
set "ROOT=%CD%"

echo === [1/4] Build regression harness ===
if not exist "%ROOT%\build" mkdir "%ROOT%\build"
g++ -std=c++17 -Wall -Wextra -I"%ROOT%\include" "%ROOT%\tests\regression.cpp" "%ROOT%\src\UI\EditorPanels.cpp" "%ROOT%\src\Core\ProjectManager.cpp" "%ROOT%\src\Graphics\WinAPIGraphics.cpp" -o "%ROOT%\build\regression.exe" -static -static-libgcc -static-libstdc++ -lgdi32 -lgdiplus -lcomctl32 -lcomdlg32 -luser32
if errorlevel 1 (
  echo ERROR: regression harness build failed
  exit /b 1
)

echo === [2/4] Run regression harness ===
"%ROOT%\build\regression.exe"
if errorlevel 1 (
  echo ERROR: regression harness failed
  exit /b 1
)

echo === [3/4] NSIS silent install test ===
set "SETUP=%ROOT%\dist\NovellEngine-Setup-0.1.3.exe"
if not exist "%SETUP%" (
  echo Installer not found, running package.bat...
  call "%~dp0..\package.bat"
  if errorlevel 1 exit /b 1
)
if not exist "%SETUP%" (
  echo ERROR: installer not built: %SETUP%
  exit /b 1
)
set "PARENT=%TEMP%\vne_regress"
set "ITMP=%PARENT%\install"
if exist "%PARENT%" rmdir /s /q "%PARENT%"
mkdir "%PARENT%"
"%SETUP%" /S /D=%ITMP%
if errorlevel 1 (
  echo ERROR: installer silent install failed, code %ERRORLEVEL%
  exit /b 1
)
if not exist "%ITMP%\NovellEngine.exe" ( echo ERROR: NovellEngine.exe not installed & exit /b 1 )
if not exist "%ITMP%\Uninstall.exe" ( echo ERROR: Uninstall.exe missing & exit /b 1 )
if not exist "%ITMP%\assets\Images" ( echo ERROR: assets folder not installed & exit /b 1 )
echo INSTALL_OK

echo === [4/4] Launch installed exe, then uninstall ===
powershell -NoProfile -ExecutionPolicy Bypass -Command "$p = Start-Process -FilePath '%ITMP%\NovellEngine.exe' -PassThru; Start-Sleep -Seconds 2; if ($p.HasExited) { Write-Host ('INSTALLED_APP_EXITED rc=' + $p.ExitCode); exit 1 } else { Write-Host ('INSTALLED_APP_RUNNING pid=' + $p.Id); Stop-Process -Id $p.Id -Force }"
if errorlevel 1 (
  echo ERROR: installed app failed to stay running
  exit /b 1
)
if exist "%PARENT%\assets" (
  echo ERROR: installed app created assets in parent folder - wrong working directory
  exit /b 1
)
"%ITMP%\Uninstall.exe" /S _?=%ITMP%
ping -n 3 127.0.0.1 >nul
if exist "%ITMP%\NovellEngine.exe" (
  echo ERROR: uninstaller left NovellEngine.exe
  exit /b 1
)
if exist "%PARENT%" rmdir /s /q "%PARENT%"
echo INSTALLER_TEST_OK

echo === ALL TESTS PASSED ===
exit /b 0
