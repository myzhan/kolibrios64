@echo off
setlocal
python "%~dp0tools\run-qemu-debug.py" --desktop --display sdl %*
exit /b %errorlevel%
