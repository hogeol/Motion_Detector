# Installation Guide

## Quick Start (Windows - Pre-built)

If you downloaded a release package with pre-built executables:

1. **Extract the package**
2. **Run directly:**
   ```cmd
   main_motion.exe
   ```

That's it! The release package includes all necessary DLLs.

---

## Build from Source

### Prerequisites

#### Windows
- **Visual Studio 2022** (Community Edition or higher)
  - Install "Desktop development with C++" workload
- **OpenCV 4.10.0 or higher**
  - Download from: https://opencv.org/releases/
  - Extract to `D:\opencv-4.10.0\` (or modify paths in build scripts)

#### Linux/macOS
```bash
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install build-essential g++ libopencv-dev

# macOS (Homebrew)
brew install opencv
```

### Build Steps

#### Windows

1. **Clone the repository:**
   ```cmd
   git clone https://github.com/YOUR_USERNAME/Motion_Detector.git
   cd Motion_Detector
   ```

2. **Build:**
   ```cmd
   build.bat
   ```

3. **Deploy (copy OpenCV DLLs):**
   ```cmd
   deploy.bat
   ```

4. **Run:**
   ```cmd
   main_motion.exe
   ```

#### Linux/macOS

1. **Clone the repository:**
   ```bash
   git clone https://github.com/YOUR_USERNAME/Motion_Detector.git
   cd Motion_Detector
   ```

2. **Make scripts executable:**
   ```bash
   chmod +x build.sh deploy.sh run.sh
   ```

3. **Build:**
   ```bash
   ./build.sh
   ```

4. **Deploy (optional):**
   ```bash
   ./deploy.sh
   ```

5. **Run:**
   ```bash
   ./run.sh
   ```

---

## Troubleshooting

### Windows

**Error: opencv_world4100.dll not found**
- Run `deploy.bat` to copy the DLL to the project folder
- Or manually copy `opencv_world4100.dll` from `D:\opencv-4.10.0\build\x64\vc17\bin\`

**Error: Cannot find Haar Cascade files**
- Ensure `data/` folder exists with:
  - `haarcascade_frontalface_default.xml`
  - `haarcascade_eye.xml`

**Build fails: vcvars64.bat not found**
- Update the path in `build.bat` to match your Visual Studio installation

### Linux/macOS

**Error: libopencv_*.so not found**
- Set library path:
  ```bash
  export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH
  ```
- Or run `./deploy.sh` to copy libraries locally

**Error: Cannot open camera**
- Check camera permissions
- Try different camera index (0, 1, 2) when prompted

---

## Configuration

### Camera Selection
When running the program, you'll be prompted:
```
Select camera index (0=built-in, 1=external, 2=external 2) [default: 2]:
```

- **0** = Built-in webcam
- **1** = First external camera
- **2** = Second external camera

### OpenCV Path (if different)

**Windows** - Edit `build.bat` and `deploy.bat`:
```batch
set OPENCV_DIR=YOUR_PATH_TO_OPENCV
```

**Linux/macOS** - Edit `build.sh` and `deploy.sh`:
```bash
OPENCV_INCLUDE="/your/opencv/include/path"
OPENCV_LIB="/your/opencv/lib/path"
```

---

## Creating a Portable Release Package

### Windows

1. Build the project:
   ```cmd
   build.bat
   ```

2. Create release folder:
   ```cmd
   mkdir release
   copy main_motion.exe release\
   copy D:\opencv-4.10.0\build\x64\vc17\bin\opencv_world4100.dll release\
   xcopy /E /I data release\data
   copy README.md release\
   ```

3. Zip the `release` folder for distribution

### Linux/macOS

1. Build the project:
   ```bash
   ./build.sh
   ```

2. Create release package:
   ```bash
   mkdir release
   cp main_motion release/
   cp -r data release/
   cp README.md release/
   ```

3. Create tarball:
   ```bash
   tar -czf motion_detector_release.tar.gz release/
   ```

---

## System Requirements

- **OS**: Windows 10/11, Linux (Ubuntu 18.04+), macOS 10.14+
- **RAM**: Minimum 4GB (8GB recommended)
- **CPU**: Multi-core processor recommended
- **Camera**: USB webcam or built-in camera
- **Disk Space**: ~50MB for application + OpenCV libraries

---

## Support

For issues or questions:
- Create an issue on GitHub
- Check existing issues for solutions
- Provide system information and error messages when reporting bugs
