#!/bin/bash
# Smart Motion Detection Security Camera - Build Script

echo "========================================"
echo "Building Motion Detector Project"
echo "========================================"
echo ""

# OpenCV configuration (adjust based on your installation)
OPENCV_INCLUDE="/usr/local/include/opencv4"
OPENCV_LIB="/usr/local/lib"

# Check if directories exist
if [ ! -d "$OPENCV_INCLUDE" ]; then
    echo "Warning: OpenCV include directory not found at $OPENCV_INCLUDE"
    echo "Please update OPENCV_INCLUDE variable in this script."
    echo "Common locations: /usr/local/include/opencv4, /usr/include/opencv4"
fi

# Compiler flags
CXX="g++"
CXXFLAGS="-std=c++17 -Wall -O2"
OPENCV_LIBS="-lopencv_core -lopencv_imgproc -lopencv_highgui -lopencv_imgcodecs -lopencv_videoio -lopencv_objdetect"

# Build class-based version (main_motion)
echo "Compiling motion detector..."
$CXX $CXXFLAGS -I"$OPENCV_INCLUDE" -Iinclude \
    src/main_motion.cpp src/MotionDetector.cpp \
    -L"$OPENCV_LIB" $OPENCV_LIBS \
    -o main_motion

if [ $? -eq 0 ]; then
    echo "[OK] main_motion compiled successfully"
else
    echo "[ERROR] Failed to compile main_motion"
    exit 1
fi

echo ""
echo "========================================"
echo "Build completed successfully!"
echo "========================================"
echo ""
echo "Output file: main_motion"
echo ""
echo "To run: ./run.sh"
