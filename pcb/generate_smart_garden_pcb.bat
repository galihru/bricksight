@echo off
REM Smart Garden PCB Generator with KLayout
REM This script searches for KLayout installation and generates PCB

echo Smart Garden PCB Generator
echo ===========================
echo.

REM Search for KLayout installation
set KLAYOUT_PATH=

REM Check common installation paths
if exist "C:\Program Files\KLayout\klayout_app.exe" (
    set KLAYOUT_PATH=C:\Program Files\KLayout\klayout_app.exe
) else if exist "C:\Program Files (x86)\KLayout\klayout_app.exe" (
    set KLAYOUT_PATH=C:\Program Files ^(x86^)\KLayout\klayout_app.exe
) else if exist "C:\Users\%USERNAME%\AppData\Local\KLayout\klayout_app.exe" (
    set KLAYOUT_PATH=C:\Users\%USERNAME%\AppData\Local\KLayout\klayout_app.exe
) else if exist ".\klayout\klayout_app.exe" (
    set KLAYOUT_PATH=.\klayout\klayout_app.exe
) else if exist "klayout_app.exe" (
    set KLAYOUT_PATH=klayout_app.exe
) else (
    echo Warning: KLayout not found in standard locations.
    echo Please install KLayout from: https://www.klayout.de/
    echo.
    echo Alternative: You can still use the generated files manually:
    echo - smart_garden_klayout.py (KLayout script)
    echo - smart_garden_pcb.json (PCB description)
    echo - component_placement.txt (Component placement)
    echo - bill_of_materials.txt (BOM)
    echo.
    goto :manual_mode
)

echo Found KLayout at: %KLAYOUT_PATH%
echo.

echo Generating PCB files...
python generate_pcb_standalone.py

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Running KLayout to generate GDS file...
    "%KLAYOUT_PATH%" -b -r smart_garden_klayout.py
    
    if %ERRORLEVEL% EQU 0 (
        echo.
        echo ✓ PCB layout generated successfully!
        echo ✓ Output files created:
        echo   - smart_garden_pcb.gds (PCB layout)
        echo   - smart_garden_pcb.json (PCB description)
        echo   - component_placement.txt (Placement guide)
        echo   - bill_of_materials.txt (BOM)
        echo.
        
        set /p OPEN_GDS="Open the PCB layout in KLayout? (y/n): "
        if /i "%OPEN_GDS%"=="y" (
            "%KLAYOUT_PATH%" smart_garden_pcb.gds
        )
    ) else (
        echo ✗ Error running KLayout script
        goto :manual_mode
    )
) else (
    echo ✗ Error running PCB generator
    goto :error_end
)

goto :success_end

:manual_mode
echo.
echo =================================
echo Manual PCB Generation Instructions
echo =================================
echo.
echo 1. Install KLayout from: https://www.klayout.de/
echo 2. Open KLayout application
echo 3. Create a new layout (Ctrl+N)
echo 4. Run the script: File > Run Script
echo 5. Select: smart_garden_klayout.py
echo.
echo Or use the generated files:
echo - smart_garden_pcb.json: PCB specifications
echo - component_placement.txt: Component locations
echo - bill_of_materials.txt: Parts list
echo.
goto :success_end

:error_end
echo.
echo An error occurred during PCB generation.
echo Please check the error messages above.
goto :end

:success_end
echo.
echo PCB generation process completed!
echo.
echo Next steps:
echo 1. Review the generated PCB layout
echo 2. Check component placement and routing
echo 3. Verify the bill of materials
echo 4. Send to PCB manufacturer (e.g., JLCPCB, PCBWay)
echo.
echo For PCB manufacturing:
echo - Board size: 100mm x 80mm
echo - Layer count: 2 layers
echo - Thickness: 1.6mm
echo - Min trace width: 0.1mm
echo - Min via size: 0.2mm
echo - Surface finish: HASL or ENIG
echo - Soldermask: Green
echo - Silkscreen: White
echo.

:end
echo Press any key to exit...
pause > nul
