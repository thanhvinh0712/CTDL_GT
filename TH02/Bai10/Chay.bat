@echo off
cd /d "%~dp0"
where g++ >nul 2>nul
if errorlevel 1 (
  if exist "C:\msys64\ucrt64\bin\g++.exe" (set "PATH=C:\msys64\ucrt64\bin;%PATH%")
)
g++ -std=c++17 -Wall -Wextra "Bai10.cpp" -o ChuongTrinh.exe
if errorlevel 1 exit /b 1
ChuongTrinh.exe
