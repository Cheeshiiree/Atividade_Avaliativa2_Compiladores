@echo off
cd /d "%~dp0"
if not defined BISON_PKGDATADIR (
    for /f "delims=" %%i in ('where /r "%LOCALAPPDATA%\Microsoft\WinGet\Packages" m4sugar.m4 2^>nul') do @set "BISON_PKGDATADIR=%%~dpi.."
)
win_bison -d -v parser.y
if errorlevel 1 exit /b 1
win_flex scanner.l
if errorlevel 1 exit /b 1
gcc -std=c99 parser.tab.c lex.yy.c ast.c simbolos.c semantico.c main.c -o alg26.exe
if errorlevel 1 exit /b 1
gcc -std=c99 -Wall -Wextra menu.c -o Alg26_Menu.exe
if errorlevel 1 exit /b 1
echo Compilacao concluida: alg26.exe e Alg26_Menu.exe.
