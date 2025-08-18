# Smart Garden System - Makefile
# AIdenation Project Build System

# Project Configuration
PROJECT_NAME = SmartGarden
VERSION = 1.0.0
AUTHOR = AIdenation Team

# Paths
SRC_DIR = src
INCLUDE_DIR = include
ARDUINO_DIR = arduino
PCB_DIR = pcb
WEB_DIR = web
BUILD_DIR = build
DIST_DIR = dist

# Tools
ARDUINO_CLI = arduino-cli
KLAYOUT = C:\Users\asus\public\klayout-0.29.8-win64\klayout_app.exe
ZIP = 7z

# Board Configuration
BOARD = esp32:esp32:esp32
PORT = COM3

.PHONY: all build upload pcb web clean help install-deps check-tools

# Default target
all: check-tools build

# Help target
help:
	@echo Smart Garden System - Build Commands
	@echo ====================================
	@echo.
	@echo Available targets:
	@echo   build        - Compile Arduino code
	@echo   upload       - Upload to microcontroller
	@echo   pcb          - Generate PCB layout
	@echo   web          - Package web interface
	@echo   clean        - Clean build files
	@echo   install-deps - Install required dependencies
	@echo   check-tools  - Check if required tools are installed
	@echo   package      - Create distribution package
	@echo   all          - Build everything
	@echo.
	@echo Configuration:
	@echo   Board: $(BOARD)
	@echo   Port: $(PORT)
	@echo.

# Check if required tools are installed
check-tools:
	@echo Checking required tools...
	@where arduino-cli >nul 2>&1 || (echo ERROR: arduino-cli not found! Install from: https://arduino.github.io/arduino-cli/ && exit 1)
	@if not exist "$(KLAYOUT)" (echo ERROR: KLayout not found at $(KLAYOUT) && exit 1)
	@echo ✓ All required tools found

# Install Arduino dependencies
install-deps:
	@echo Installing Arduino dependencies...
	arduino-cli core update-index
	arduino-cli core install esp32:esp32
	arduino-cli lib install "ArduinoJson@6.21.3"
	arduino-cli lib install "DHT sensor library@1.4.4"
	arduino-cli lib install "LiquidCrystal I2C@1.1.2"
	@echo ✓ Dependencies installed

# Build Arduino code
build: check-tools
	@echo Building $(PROJECT_NAME) v$(VERSION)...
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	arduino-cli compile --fqbn $(BOARD) --output-dir "$(BUILD_DIR)" "$(ARDUINO_DIR)"
	@echo ✓ Build completed

# Upload to microcontroller
upload: build
	@echo Uploading to $(BOARD) on $(PORT)...
	arduino-cli upload --fqbn $(BOARD) --port $(PORT) --input-dir "$(BUILD_DIR)"
	@echo ✓ Upload completed

# Generate PCB layout
pcb:
	@echo Generating PCB layout...
	@cd "$(PCB_DIR)" && "$(KLAYOUT)" -b -r generate_pcb_layout.py
	@echo ✓ PCB layout generated: $(PCB_DIR)\smart_garden_pcb.gds

# Package web interface
web:
	@echo Packaging web interface...
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	@if not exist "$(BUILD_DIR)\web" mkdir "$(BUILD_DIR)\web"
	copy "$(WEB_DIR)\*" "$(BUILD_DIR)\web\"
	@echo ✓ Web interface packaged

# Clean build files
clean:
	@echo Cleaning build files...
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
	@if exist "$(DIST_DIR)" rmdir /s /q "$(DIST_DIR)"
	@if exist "$(PCB_DIR)\smart_garden_pcb.gds" del "$(PCB_DIR)\smart_garden_pcb.gds"
	@echo ✓ Clean completed

# Create distribution package
package: all web pcb
	@echo Creating distribution package...
	@if not exist "$(DIST_DIR)" mkdir "$(DIST_DIR)"
	
	REM Copy source files
	xcopy "$(SRC_DIR)" "$(DIST_DIR)\$(PROJECT_NAME)-$(VERSION)\src\" /s /i
	xcopy "$(INCLUDE_DIR)" "$(DIST_DIR)\$(PROJECT_NAME)-$(VERSION)\include\" /s /i
	xcopy "$(ARDUINO_DIR)" "$(DIST_DIR)\$(PROJECT_NAME)-$(VERSION)\arduino\" /s /i
	xcopy "$(WEB_DIR)" "$(DIST_DIR)\$(PROJECT_NAME)-$(VERSION)\web\" /s /i
	
	REM Copy PCB files
	xcopy "$(PCB_DIR)" "$(DIST_DIR)\$(PROJECT_NAME)-$(VERSION)\pcb\" /s /i
	
	REM Copy documentation
	copy "README.md" "$(DIST_DIR)\$(PROJECT_NAME)-$(VERSION)\"
	copy "LIBRARIES.md" "$(DIST_DIR)\$(PROJECT_NAME)-$(VERSION)\"
	copy "library.json" "$(DIST_DIR)\$(PROJECT_NAME)-$(VERSION)\"
	
	REM Copy build artifacts
	xcopy "$(BUILD_DIR)" "$(DIST_DIR)\$(PROJECT_NAME)-$(VERSION)\build\" /s /i
	
	REM Create ZIP archive
	cd "$(DIST_DIR)" && "$(ZIP)" a -tzip "$(PROJECT_NAME)-$(VERSION).zip" "$(PROJECT_NAME)-$(VERSION)\*"
	
	@echo ✓ Distribution package created: $(DIST_DIR)\$(PROJECT_NAME)-$(VERSION).zip

# Monitor serial output
monitor:
	@echo Monitoring serial output on $(PORT)...
	arduino-cli monitor --port $(PORT) --config baudrate=115200

# Flash firmware with specific options
flash: build
	@echo Flashing firmware with specific options...
	arduino-cli upload --fqbn $(BOARD) --port $(PORT) --input-dir "$(BUILD_DIR)" --verify

# Backup current configuration
backup:
	@echo Creating configuration backup...
	@if not exist "backups" mkdir "backups"
	@for /f "tokens=2 delims==" %%a in ('wmic OS Get localdatetime /value') do set "dt=%%a"
	@set "YY=%dt:~2,2%" & set "YYYY=%dt:~0,4%" & set "MM=%dt:~4,2%" & set "DD=%dt:~6,2%"
	@set "HH=%dt:~8,2%" & set "Min=%dt:~10,2%" & set "Sec=%dt:~12,2%"
	@set "timestamp=%YYYY%-%MM%-%DD%_%HH%-%Min%-%Sec%"
	"$(ZIP)" a -tzip "backups\smartgarden-backup-%timestamp%.zip" "$(ARDUINO_DIR)\*" "$(SRC_DIR)\*" "$(INCLUDE_DIR)\*"
	@echo ✓ Backup created: backups\smartgarden-backup-%timestamp%.zip

# Development server (if using local testing)
serve:
	@echo Starting development server...
	cd "$(WEB_DIR)" && python -m http.server 8080
	@echo Web interface available at: http://localhost:8080

# Validate code syntax
validate:
	@echo Validating Arduino code syntax...
	arduino-cli compile --verify --fqbn $(BOARD) "$(ARDUINO_DIR)"
	@echo ✓ Code syntax validation completed

# Generate documentation
docs:
	@echo Generating documentation...
	@echo This would run Doxygen or similar documentation generator
	@echo ✓ Documentation generated (placeholder)

# Run unit tests (if implemented)
test:
	@echo Running unit tests...
	@echo This would run any implemented unit tests
	@echo ✓ Tests completed (placeholder)

# Quick build and upload
quick: build upload monitor

# Production build with optimizations
production: check-tools
	@echo Building production version...
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	arduino-cli compile --fqbn $(BOARD) --output-dir "$(BUILD_DIR)" --optimize-for-debug=false "$(ARDUINO_DIR)"
	@echo ✓ Production build completed
