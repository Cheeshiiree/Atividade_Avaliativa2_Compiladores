@echo off
setlocal
cd /d "%~dp0"
call compilar.bat
if errorlevel 1 exit /b 1
powershell -NoProfile -Command "$ErrorActionPreference='Stop'; $files=@('Alg26_Menu.exe','alg26.exe','parser.output','exemplo.alg','controle.alg','tipos.alg','erro_semantico.alg','erro_sintatico.alg','erros.alg','LEIA-ME.txt'); Compress-Archive -LiteralPath $files -DestinationPath 'Alg26_Distribuicao.zip' -Force"
if errorlevel 1 exit /b 1
echo Pacote criado: Alg26_Distribuicao.zip
