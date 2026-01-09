@echo off
REM Dragon Zone Build Script for Windows

echo ========================================
echo    Dragon Zone Build Script (Windows)
echo ========================================
echo.

REM Check for g++
where g++ >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: g++ compiler not found!
    echo Please install MinGW or Visual Studio
    echo.
    pause
    exit /b 1
)

echo Building Dragon Zone...
echo.

REM Compile the game
REM Note: Adjust SDL2 paths according to your installation
g++ -std=c++11 -Wall -Wextra -O2 -o dragon_zone.exe dragon_zone.cpp ^
    -I"C:/SDL2/include" -L"C:/SDL2/lib" ^
    -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful!
    echo.
    echo Starting Dragon Zone...
    echo.
    echo Controls:
    echo   1-4: Select Dragon
    echo   ENTER: Start Game
    echo   WASD/Arrows: Move
    echo   SPACE: Fire
    echo   ESC: Menu/Quit
    echo.
    echo ========================================
    echo.
    dragon_zone.exe
) else (
    echo.
    echo Build failed!
    echo.
    echo Make sure SDL2 and SDL2_ttf are installed and paths are correct.
    echo Edit build.bat to adjust SDL2 include/lib paths.
    echo.
    pause
    exit /b 1
)
