# Smart Motion Detection Security Camera

Intelligent motion detection security camera system based on face recognition using OpenCV

## Prerequisites

### Required Software

#### 1. OpenCV 4.10.0 or higher
**Linux/macOS:**
```bash
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install libopencv-dev

# macOS (Homebrew)
brew install opencv

# Build from source (version 4.10.0)
cd ~
wget -O opencv.zip https://github.com/opencv/opencv/archive/4.10.0.zip
unzip opencv.zip
cd opencv-4.10.0
mkdir build && cd build
cmake ..
make -j$(nproc)
sudo make install
```

**Windows:**
- Download OpenCV 4.10.0: https://opencv.org/releases/
- Extract to: `D:\opencv-4.10.0\` (or your preferred location)
- Add to system PATH: `D:\opencv-4.10.0\build\x64\vc17\bin`

#### 2. C++ Compiler
**Linux/macOS:**
```bash
# Ubuntu/Debian
sudo apt-get install build-essential g++

# macOS (Xcode Command Line Tools)
xcode-select --install
```

**Windows:**
- Visual Studio 2022 Community Edition (free)
- Select "Desktop development with C++" workload during installation

#### 3. Haar Cascade Files
Automatically included with OpenCV installation:
- Linux/macOS: `/usr/local/share/opencv4/haarcascades/`
- Windows: `D:/opencv-4.10.0/build/etc/haarcascades/`

Required files:
- `haarcascade_frontalface_default.xml`
- `haarcascade_eye.xml`

**Note:** You may need to update Haar Cascade paths in the code according to your environment.

### System Requirements
- **OS**: Linux, macOS, Windows 10/11
- **RAM**: Minimum 4GB (8GB recommended)
- **CPU**: Multi-core processor recommended
- **Camera**: USB webcam or built-in camera

---

## Project Structure

```
Motion_Detector/
├── include/
│   └── MotionDetector.h         # MotionDetector class declaration
├── src/
│   ├── MotionDetector.cpp        # MotionDetector class implementation
│   └── main_motion.cpp           # Main program
├── build.sh                      # Build script (Linux/macOS)
├── run.sh                        # Run script (Linux/macOS)
├── build.bat                     # Build script (Windows)
├── run.bat                       # Run script (Windows)
└── README.md                     # Project documentation
```

## Class Design

### MotionDetector Class

Object-oriented class that encapsulates motion detection functionality.

#### Key Features

**1. Initialization and Execution**
- `initialize(int cameraIndex)` - Initialize camera and Cascade classifiers
- `run()` - Execute main detection loop

**2. Configuration Methods**
- `setMotionThreshold(int)` - Set motion detection sensitivity
- `setMinContourArea(int)` - Set minimum motion area size

**3. Core Functionality**
- Person-based motion detection (only within face regions)
- Eye state detection (open/closed)
- Real-time sensitivity adjustment
- Adaptive background learning

#### Key Member Variables

```cpp
// Camera and video
VideoCapture camera;
VideoWriter videoWriter;

// Cascade classifiers
CascadeClassifier faceCascade;
CascadeClassifier eyeCascade;

// Motion detection settings
int motionThreshold;        // Pixel change threshold (default: 25)
int minContourArea;         // Minimum area size (default: 13500)
double learningRate;        // Background learning rate (default: 0.1)
```

#### Key Methods

```cpp
// Frame processing
void processFrame();                    // Process one frame
bool detectMotion(const Mat& frame);    // Detect motion
void detectFacesAndEyes(const Mat& frame, vector<Rect>& faces);

// UI drawing
void drawUI(Mat& displayFrame, ...);
void drawSensitivitySettings(Mat& displayFrame);
void drawPersonInfo(Mat& displayFrame, ...);

// Key input handling
void handleKeyInput(int key);
```

## Compilation

### Quick Method (Recommended)

**Linux/macOS:**
```bash
chmod +x build.sh  # First time only
./build.sh
```

**Windows:**
```cmd
build.bat
```

### Manual Compilation

#### Linux/macOS

```bash
cd Motion_Detector
g++ -std=c++17 -Wall -O2 \
    -I/usr/local/include/opencv4 -Iinclude \
    src/main_motion.cpp src/MotionDetector.cpp \
    -L/usr/local/lib \
    -lopencv_core -lopencv_imgproc -lopencv_highgui \
    -lopencv_imgcodecs -lopencv_videoio -lopencv_objdetect \
    -o main_motion
```

#### Windows

```powershell
cd Motion_Detector
cmd /c '"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1 && cl /EHsc /I"D:\opencv-4.10.0\build\include" /I"include" src\main_motion.cpp src\MotionDetector.cpp /link /LIBPATH:"D:\opencv-4.10.0\build\x64\vc17\lib" opencv_world4100.lib /OUT:main_motion.exe'
```

## Execution

### Quick Method (Recommended)

**Linux/macOS:**
```bash
chmod +x run.sh  # First time only
./run.sh
```

**Windows:**
```cmd
run.bat
```

Enter camera index when prompted.

### Manual Execution

#### Linux/macOS

```bash
export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH
./main_motion
```

#### Windows

```powershell
$env:PATH = "D:\opencv-4.10.0\build\x64\vc17\bin;$env:PATH"
.\main_motion.exe
```

## Usage

### 1. On Startup
- Select camera index (0: built-in, 1/2: external)
- Stay still for 3 seconds for background learning

### 2. Real-time Controls
- **ESC** - Exit program
- **R** - Reset background
- **+** - Increase sensitivity
- **-** - Decrease sensitivity

### 3. On-Screen Information
- **Top Left**: Monitoring status and detected person count
- **Bottom**: Sensitivity settings (Threshold, Min Area)
- **Top Center** (2 seconds): Sensitivity change notification

## Class Usage Examples

### Basic Usage
```cpp
#include "MotionDetector.h"

int main() {
    MotionDetector detector;
    
    if (!detector.initialize(0)) {  // Camera 0
        return -1;
    }
    
    detector.run();
    return 0;
}
```

### Custom Configuration
```cpp
#include "MotionDetector.h"

int main() {
    MotionDetector detector;
    
    // Adjust settings
    detector.setMotionThreshold(25);      // Lower sensitivity
    detector.setMinContourArea(20000);    // Detect only large movements
    
    if (!detector.initialize(2)) {  // External camera 2
        return -1;
    }
    
    detector.run();
    return 0;
}
```

## Key Features

### 1. Person-Based Motion Detection
- Detects faces first, then monitors motion only around face regions
- Reduces false positives (ignores background movement)

### 2. Eye State Detection
- Detects eyes using Haar Cascade
- 2 or more detected: "Eyes: OPEN" (green)
- 1 or less: "Eyes: CLOSED" (red)

### 3. Adaptive Background Learning
- Continuously updates background
- Automatically adapts to lighting changes
- Learning rate: 0.1 (10% update per frame)

### 4. Real-time UI
- Face/eye detection visualization
- Motion areas displayed with red boxes
- Real-time sensitivity display

## Technology Stack

- **OpenCV 4.10.0**: Computer vision library
- **C++17**: Modern C++ features
- **g++/GCC** (Linux/macOS) or **MSVC** (Windows): C++ compiler
- **Haar Cascade**: Face/eye detection algorithm

## Performance Optimization

- Frame difference + moving average algorithm
- Gaussian Blur for noise reduction
- Morphological operations (dilation/erosion)
- Efficient contour detection

## Future Development Plans

- [ ] Multi-camera support
- [ ] Cloud storage integration
- [ ] Mobile notifications
- [ ] Face recognition (identity verification)
- [ ] Configuration file (JSON/XML)
- [ ] GUI settings window

## License

Free to use for personal and educational purposes.

## Contact

Please submit project-related inquiries through GitHub Issues.
