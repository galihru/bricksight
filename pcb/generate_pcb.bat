@echo off
REM Smart Garden PCB Generator Script
REM This script generates the PCB layout using KLayout

echo Smart Garden PCB Generator
echo ==============================
echo.

REM Check if KLayout is available
if exist "C:\Users\asus\public\klayout-0.29.8-win64\klayout_app.exe" (
    set KLAYOUT_PATH=C:\Users\asus\public\klayout-0.29.8-win64\klayout_app.exe
) else (
    echo Error: KLayout not found!
    echo Please ensure KLayout is installed in the expected location.
    pause
    exit /b 1
)

echo Found KLayout at: %KLAYOUT_PATH%
echo.

REM Change to PCB directory
cd /d "C:\Users\asus\public\smartgarden\pcb"

echo Generating PCB layout...
echo.

REM Run the PCB generator script
"%KLAYOUT_PATH%" -b -r generate_pcb_layout.py

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ✓ PCB layout generated successfully!
    echo ✓ Output file: smart_garden_pcb.gds
    echo.
    
    REM Ask if user wants to open the generated PCB
    set /p OPEN_PCB="Open the generated PCB in KLayout? (y/n): "
    if /i "%OPEN_PCB%"=="y" (
        echo Opening PCB in KLayout...
        "%KLAYOUT_PATH%" smart_garden_pcb.gds
    )
) else (
    echo.
    echo ✗ Error generating PCB layout!
    echo Please check the script for errors.
)

echo.
echo Press any key to continue...
pause > nul
