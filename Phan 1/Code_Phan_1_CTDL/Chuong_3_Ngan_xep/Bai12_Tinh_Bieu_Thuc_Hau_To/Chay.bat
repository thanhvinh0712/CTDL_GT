@echo off
cd /d "%~dp0"
set "PATH=C:\msys64\ucrt64\bin;%PATH%"
where g++ >nul 2>&1
if errorlevel 1 (
 echo Khong tim thay g++. Hay cai MSYS2 hoac them g++ vao PATH.
 pause
 exit /b 1
)
g++ -std=c++17 -O2 "Bai12_Tinh_Bieu_Thuc_Hau_To.cpp" -o "ChuongTrinh.exe"
if errorlevel 1 (
 pause
 exit /b 1
)
".\ChuongTrinh.exe"
pause
