@echo off
REM Smart Garden Git Setup Script
REM This script initializes git repository and prepares for GitHub upload

echo Smart Garden Git Setup
echo ======================
echo.

cd /d "C:\Users\asus\public\smartgarden"

REM Check if git is installed
git --version >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo Error: Git is not installed or not in PATH
    echo Please install Git from: https://git-scm.com/
    pause
    exit /b 1
)

echo ✓ Git is available
echo.

REM Initialize git repository if not already initialized
if not exist ".git" (
    echo Initializing Git repository...
    git init
    echo ✓ Git repository initialized
) else (
    echo ✓ Git repository already exists
)

REM Configure git if needed (optional)
set /p GIT_NAME="Enter your Git username (or press Enter to skip): "
set /p GIT_EMAIL="Enter your Git email (or press Enter to skip): "

if not "%GIT_NAME%"=="" (
    git config user.name "%GIT_NAME%"
    echo ✓ Git username configured
)

if not "%GIT_EMAIL%"=="" (
    git config user.email "%GIT_EMAIL%"
    echo ✓ Git email configured
)

echo.
echo Adding files to Git...

REM Add all files to git
git add .

REM Check if there are any changes to commit
git diff --cached --exit-code >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo No changes to commit
) else (
    echo Creating initial commit...
    git commit -m "Initial commit: Smart Garden System v1.0

Features:
- ESP32-based IoT plant monitoring system
- Automated watering and lighting control
- Web dashboard with real-time sensor data
- AI-powered plant health recommendations
- PCB design files and component layouts
- Complete documentation and setup guides

Hardware:
- ESP32 microcontroller
- DHT22 temperature/humidity sensor  
- Soil moisture sensor
- Light dependent resistor (LDR)
- Water pump with relay control
- LED grow lights
- 20x4 I2C LCD display
- Web interface for remote monitoring

Developed by AIdenation Team"
    
    if %ERRORLEVEL% EQU 0 (
        echo ✓ Initial commit created successfully
    ) else (
        echo ✗ Error creating commit
        pause
        exit /b 1
    )
)

echo.
echo Git repository is ready!
echo.
echo Next steps to push to GitHub:
echo 1. Create a new repository on GitHub: https://github.com/new
echo 2. Use repository name: smartgarden
echo 3. Run these commands:
echo.
echo    git remote add origin https://github.com/galihru/smartgarden.git
echo    git branch -M main
echo    git push -u origin main
echo.

set /p SETUP_REMOTE="Do you want to add GitHub remote now? (y/n): "
if /i "%SETUP_REMOTE%"=="y" (
    echo.
    set /p GITHUB_URL="Enter GitHub repository URL (https://github.com/username/repo.git): "
    
    if not "!GITHUB_URL!"=="" (
        git remote add origin !GITHUB_URL!
        echo ✓ GitHub remote added
        
        echo.
        echo Setting main branch...
        git branch -M main
        
        echo.
        echo Pushing to GitHub...
        git push -u origin main
        
        if %ERRORLEVEL% EQU 0 (
            echo ✓ Successfully pushed to GitHub!
            echo ✓ Repository is now available at: !GITHUB_URL!
        ) else (
            echo ✗ Error pushing to GitHub
            echo Please check your credentials and try again
        )
    )
)

echo.
echo =================================
echo Git Setup Summary
echo =================================
echo ✓ Git repository initialized
echo ✓ Files added and committed  
echo ✓ Ready for GitHub upload
echo.
echo Repository contents:
git log --oneline -5
echo.
echo File count: 
git ls-files | find /c /v ""
echo.

echo Project is ready for GitHub submission!
echo Repository URL: https://github.com/galihru/smartgarden
echo.

pause
