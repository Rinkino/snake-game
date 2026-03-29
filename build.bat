@echo off
REM ============================================
REM  Snake Game - Windows Build Script
REM  Requires: MinGW (g++) and SFML 3.0 installed
REM ============================================

REM Set SFML path - update this to match your SFML installation
if "%SFML_DIR%"=="" set SFML_DIR=C:\SFML

echo Building Snake Game...
echo Using SFML from: %SFML_DIR%

g++ -std=c++17 ^
    -I"%SFML_DIR%\include" ^
    -L"%SFML_DIR%\lib" ^
    src\main.cpp ^
    -lsfml-graphics -lsfml-window -lsfml-system ^
    -o snake-game.exe

if %ERRORLEVEL% neq 0 (
    echo.
    echo Build FAILED.
    echo Make sure MinGW (g++) and SFML 3.0 are installed.
    echo Set the SFML_DIR environment variable if SFML is not in C:\SFML
    echo   Example: set SFML_DIR=C:\path\to\sfml
    pause
    exit /b 1
)

echo.
echo Build successful! Running snake-game.exe...
snake-game.exe
