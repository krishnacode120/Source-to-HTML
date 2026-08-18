@echo off
setlocal

gcc -Wall -Wextra -std=c11 main.c parser.c source2html.c utils.c -o source2html.exe
if errorlevel 1 exit /b 1

echo Built source2html.exe
