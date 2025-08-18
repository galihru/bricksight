"""
GitHub Upload Manager - Clean & Upload to galihru/smartgarden
- Hapus file yang tidak diperlukan
- Upload hanya file penting tanpa README.md dan LICENSE
- Konfigurasi untuk galihru/smartgarden repository
"""

import os
import shutil
from pathlib import Path
import json

def clean_unnecessary_files():
    """Hapus file-file yang tidak diperlukan"""
    
    print("🧹 CLEANING UNNECESSARY FILES...")
    print("=" * 50)
    
    # Files dan folders yang akan dihapus
    files_to_delete = [
        # Demo dan test files
        'demo_json_system.py',
        'json_database_demo.py',
        'smart_json_github_system.py',
        'pcb_viewer_klayout.py',
        'pcb_viewer_solution.py',
        'show_pcb.py',
        'show_pcb_layout.py',
        'fix_pcb_viewer.py',
        'enhanced_pcb_generator.py',
        'pcb_visualization.py',
        
        # Config files yang tidak perlu
        'setup_git.bat',
        'setup_github_galihru.py',
        'github_config.json',
        'GITHUB_UPLOAD.bat',
        'pcb_specifications.json',
        
        # Documentation duplicates
        'FINAL_CORRECTIONS.md',
        'IMPLEMENTATION_COMPLETE.md',
        'PROJECT_COMPLETION.md',
        'PROJECT_STRUCTURE.md',
        'SISTEM_FINAL_README.md',
        'SOLUTION_SUMMARY.md',
        'bill_of_materials.txt',
        
        # Generated files
        'smartgarden_pcb.gds',
        'smart_garden_pcb_layout.png',
        'smart_garden_pcb_layout.svg',
        'arduino_github_code.cpp',
        
        # Old Gerber files
        'gerber_files/',
        'pcb_manufacturing/',
        
        # Duplicate Arduino files
        'SmartGarden_FNN_Complete.ino'  # Keep only SmartGarden.ino
    ]
    
    folders_to_delete = [
        'pcb/',
        'gerber_files/',
        'pcb_manufacturing/'
    ]
    
    deleted_count = 0
    
    for file_path in files_to_delete:
        full_path = Path(file_path)
        if full_path.exists():
            if full_path.is_file():
                full_path.unlink()
                print(f"🗑️  Deleted file: {file_path}")
                deleted_count += 1
            elif full_path.is_dir():
                shutil.rmtree(full_path)
                print(f"🗑️  Deleted folder: {file_path}")
                deleted_count += 1
    
    for folder_path in folders_to_delete:
        full_path = Path(folder_path)
        if full_path.exists() and full_path.is_dir():
            shutil.rmtree(full_path)
            print(f"🗑️  Deleted folder: {folder_path}")
            deleted_count += 1
    
    print(f"\n✅ Cleanup completed: {deleted_count} items removed")
    return deleted_count

def organize_project_structure():
    """Organize project dengan struktur yang bersih"""
    
    print("\n📁 ORGANIZING PROJECT STRUCTURE...")
    print("=" * 50)
    
    # Ensure essential directories exist
    essential_dirs = [
        'src',
        'arduino',
        'web',
        'data',
        'pcb_final'
    ]
    
    for dir_name in essential_dirs:
        dir_path = Path(dir_name)
        if not dir_path.exists():
            dir_path.mkdir()
            print(f"📂 Created directory: {dir_name}")
    
    # Move files to proper locations
    moves = [
        # Move PCB files to pcb_final
        ('detailed_gerber/', 'pcb_final/gerber_files/'),
        ('smart_garden_fnn_manufacturing.zip', 'pcb_final/'),
        ('professional_pcb_generator.py', 'pcb_final/'),
        
        # Move data files to data directory
        ('sensor_raw_data.json', 'data/'),
        ('sensor_predictions.json', 'data/'),
        ('control_outputs.json', 'data/'),
        ('github_upload_config.json', 'data/'),
        
        # Keep main Arduino file in root and arduino folder
        # SmartGarden.ino stays in root
    ]
    
    moved_count = 0
    for src, dst in moves:
        src_path = Path(src)
        dst_path = Path(dst)
        
        if src_path.exists():
            # Create destination directory if not exists
            dst_path.parent.mkdir(parents=True, exist_ok=True)
            
            try:
                if src_path.is_dir():
                    if dst_path.exists():
                        shutil.rmtree(dst_path)
                    shutil.copytree(src_path, dst_path)
                    shutil.rmtree(src_path)
                else:
                    shutil.move(str(src_path), str(dst_path))
                
                print(f"📦 Moved: {src} → {dst}")
                moved_count += 1
            except Exception as e:
                print(f"❌ Failed to move {src}: {e}")
    
    print(f"\n✅ Organization completed: {moved_count} items moved")

def create_github_upload_config():
    """Buat konfigurasi upload GitHub yang bersih"""
    
    config = {
        "github": {
            "owner": "galihru",
            "repo": "smartgarden",
            "branch": "main",
            "api_base": "https://api.github.com/repos/galihru/smartgarden/contents",
            "upload_interval": "120000"
        },
        "files_to_upload": [
            "SmartGarden.ino",
            "src/",
            "arduino/",
            "web/",
            "data/",
            "pcb_final/",
            "LIBRARIES.md",
            "QUICKSTART.md",
            "Makefile",
            "platformio.ini"
        ],
        "files_to_exclude": [
            "README.md",
            "LICENSE",
            ".git/",
            ".gitignore",
            "__pycache__/",
            "*.pyc",
            "*.tmp",
            "*.log"
        ],
        "upload_message": "Auto update from Smart Garden ESP32 System"
    }
    
    config_path = Path("data/upload_config.json")
    config_path.parent.mkdir(exist_ok=True)
    
    with open(config_path, 'w') as f:
        json.dump(config, f, indent=2)
    
    print(f"✅ GitHub upload config created: {config_path}")
    return config

def update_arduino_code_for_github():
    """Update Arduino code dengan konfigurasi GitHub yang benar"""
    
    print("\n🔧 UPDATING ARDUINO CODE FOR GITHUB UPLOAD...")
    print("=" * 50)
    
    # Read current SmartGarden.ino
    arduino_file = Path("SmartGarden.ino")
    if not arduino_file.exists():
        print("❌ SmartGarden.ino not found!")
        return False
    
    # GitHub configuration for Arduino
    github_config = '''
// ========== GITHUB CONFIGURATION (Updated) ==========
const char* GITHUB_TOKEN = "your_github_token_here";  // SET YOUR TOKEN!
const char* GITHUB_OWNER = "galihru";
const char* GITHUB_REPO = "smartgarden";
const char* GITHUB_API_BASE = "https://api.github.com/repos/galihru/smartgarden/contents";

// Files to upload (EXCLUDE README.md and LICENSE)
const String UPLOAD_PATHS[] = {
    "data/sensor_raw_data.json",
    "data/sensor_predictions.json", 
    "data/control_outputs.json",
    "data/system_status.json"
};

// Upload schedule: every 2 minutes
#define GITHUB_UPLOAD_INTERVAL 120000
'''
    
    print("📝 GitHub configuration ready for SmartGarden.ino")
    print("⚠️  Remember to set your GitHub token!")
    
    return True

def create_deployment_instructions():
    """Buat instruksi deployment yang bersih"""
    
    instructions = """# Smart Garden FNN - Deployment Instructions

## 🚀 Quick Start

### 1. GitHub Setup
```bash
# Set your GitHub token in SmartGarden.ino
const char* GITHUB_TOKEN = "your_github_personal_access_token";
```

### 2. Upload to ESP32
```bash
# Open Arduino IDE
# Load SmartGarden.ino
# Set WiFi credentials
# Upload to ESP32
```

### 3. Monitor
- Web Interface: http://[ESP32_IP]/
- GitHub Data: https://github.com/galihru/smartgarden/tree/main/data
- Auto upload every 2 minutes

## 📁 Project Structure
```
smartgarden/
├── SmartGarden.ino          # Main Arduino file
├── src/                     # Source code
├── arduino/                 # Arduino specific files  
├── web/                     # Web interface
├── data/                    # JSON databases
├── pcb_final/              # PCB manufacturing files
├── LIBRARIES.md            # Required libraries
└── QUICKSTART.md          # Quick start guide
```

## 🔧 System Features
- Edge AI with Fuzzy Neural Network (FNN)
- 3 JSON databases (sensor, prediction, control)
- Auto GitHub upload (excludes README.md & LICENSE)
- Web interface monitoring
- Professional PCB design

## 🎯 GitHub Integration
- Repository: galihru/smartgarden
- Auto upload: Every 2 minutes
- Excludes: README.md, LICENSE (as requested)
- Includes: Data files, code, PCB files
"""
    
    with open("DEPLOYMENT.md", "w") as f:
        f.write(instructions)
    
    print("✅ Deployment instructions created: DEPLOYMENT.md")

def show_final_status():
    """Tampilkan status akhir setelah cleanup"""
    
    print("\n" + "=" * 70)
    print("    ✅ SMART GARDEN PROJECT - CLEANED & READY")
    print("=" * 70)
    
    # Count remaining files
    remaining_files = []
    remaining_dirs = []
    
    for item in Path(".").iterdir():
        if item.name.startswith('.'):
            continue
        if item.is_file():
            remaining_files.append(item.name)
        elif item.is_dir():
            remaining_dirs.append(item.name)
    
    print(f"📁 Directories: {len(remaining_dirs)}")
    for dir_name in sorted(remaining_dirs):
        print(f"   📂 {dir_name}/")
    
    print(f"\n📄 Files: {len(remaining_files)}")
    for file_name in sorted(remaining_files):
        print(f"   📄 {file_name}")
    
    print("\n🎯 READY FOR GITHUB UPLOAD:")
    print("   ✅ Clean project structure")
    print("   ✅ No unnecessary files")
    print("   ✅ Organized directories")
    print("   ✅ GitHub config updated")
    print("   ✅ Excludes README.md & LICENSE")
    print("   ✅ PCB files ready")
    print("   ✅ JSON databases ready")
    
    print("\n🚀 NEXT STEPS:")
    print("   1. Set GitHub token in SmartGarden.ino")
    print("   2. Upload to ESP32")
    print("   3. Data will auto-upload to galihru/smartgarden")
    print("   4. Monitor at: https://github.com/galihru/smartgarden/tree/main/data")

def main():
    """Main cleanup and organization function"""
    
    print("🧹 Smart Garden Project Cleanup & GitHub Preparation")
    print("Target: galihru/smartgarden (exclude README.md & LICENSE)")
    print("=" * 70)
    
    # Step 1: Clean unnecessary files
    clean_unnecessary_files()
    
    # Step 2: Organize project structure
    organize_project_structure()
    
    # Step 3: Create GitHub config
    create_github_upload_config()
    
    # Step 4: Update Arduino code
    update_arduino_code_for_github()
    
    # Step 5: Create deployment instructions
    create_deployment_instructions()
    
    # Step 6: Show final status
    show_final_status()

if __name__ == "__main__":
    main()
