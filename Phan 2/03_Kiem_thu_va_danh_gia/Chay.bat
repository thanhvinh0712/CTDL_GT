@echo off
cd /d "%~dp0"
if exist "C:\msys64\ucrt64\bin\g++.exe" set "PATH=C:\msys64\ucrt64\bin;%PATH%"
where g++ >nul 2>&1
if errorlevel 1 (echo Khong tim thay g++. & pause & exit /b 1)
g++ -std=c++17 -Wall -Wextra KiemThu.cpp -o KiemThu.exe
if errorlevel 1 (pause & exit /b 1)
KiemThu.exe
pause
