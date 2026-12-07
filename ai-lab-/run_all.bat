@echo off
setlocal enabledelayedexpansion

if not exist build mkdir build
cd build
cmake .. > nul
if errorlevel 1 exit /b 1
cmake --build . --config Release
if errorlevel 1 exit /b 1
cd ..

for /d %%d in (Problem_*) do (
    echo ==================== %%d ====================
    if exist build\Release\%%d.exe (
        build\Release\%%d.exe
    ) else (
        build\%%d.exe
    )
)
