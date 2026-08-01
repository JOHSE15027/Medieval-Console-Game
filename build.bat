@echo off
echo Compiling Medieval Console Game...

:: Compiles *.cpp in root AND src/
g++ *.cpp src\*.cpp -I include -std=c++17 -mconsole -o game.exe

if %ERRORLEVEL% == 0 (
    echo Compilation Successful! Launching...
    game.exe
) else (
    echo Compilation Failed.
)
