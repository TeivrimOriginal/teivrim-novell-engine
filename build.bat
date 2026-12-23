@echo off
chcp 65001 >nul
cd /d "%~dp0"
echo Compiling Visual Novel Engine...

set CXX=g++
set CFLAGS=-std=c++17 -Wall -Wextra -I"%~dp0include"
set CFLAGS_EP=-std=c++17 -I"%~dp0include"
set LFLAGS=-static -static-libgcc -static-libstdc++ -lgdi32 -lgdiplus -lcomctl32 -lcomdlg32
set SRC_DIR=%~dp0src
set BUILD_DIR=%~dp0build
set OUT=%BUILD_DIR%\NovellEngine.exe

echo Using source dir: %SRC_DIR%

if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"

%CXX% -c "%SRC_DIR%\main.cpp" -o "%BUILD_DIR%\main.o" %CFLAGS% || exit /b 1
%CXX% -c "%SRC_DIR%\UI\EditorPanels.cpp" -o "%BUILD_DIR%\EditorPanels.o" %CFLAGS_EP% || exit /b 1
%CXX% -c "%SRC_DIR%\Graphics\WinAPIGraphics.cpp" -o "%BUILD_DIR%\WinAPIGraphics.o" %CFLAGS% || exit /b 1
%CXX% -c "%SRC_DIR%\Core\ProjectManager.cpp" -o "%BUILD_DIR%\ProjectManager.o" %CFLAGS% || exit /b 1

%CXX% "%BUILD_DIR%\main.o" "%BUILD_DIR%\EditorPanels.o" "%BUILD_DIR%\WinAPIGraphics.o" "%BUILD_DIR%\ProjectManager.o" -o "%OUT%" %CFLAGS% %LFLAGS% || exit /b 1

echo Build successful!
if /i "%~1"=="nolaunch" exit /b 0
start "" "%OUT%"