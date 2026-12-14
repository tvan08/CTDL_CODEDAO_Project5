@echo off
setlocal EnableDelayedExpansion

set "SOURCES="

for %%F in (*.cpp) do (
    set "SOURCES=!SOURCES! "%%F""
)

g++ -std=c++11 -Wall -Wextra !SOURCES! -o QuanLyChuyenBay.exe

if errorlevel 1 (
    echo Bien dich that bai!
    pause
    exit /b 1
)

echo Bien dich thanh cong!
pause
