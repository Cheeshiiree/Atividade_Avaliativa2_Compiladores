@echo off
cd /d "%~dp0"
if not exist Alg26_Menu.exe (
    call compilar.bat
    if errorlevel 1 (
        pause
        exit /b 1
    )
)
if not exist alg26.exe (
    call compilar.bat
    if errorlevel 1 (
        pause
        exit /b 1
    )
)
Alg26_Menu.exe
