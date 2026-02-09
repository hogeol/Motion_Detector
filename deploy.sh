#!/bin/bash
# Deploy script - Copies OpenCV shared libraries for standalone execution

echo "========================================"
echo "Deploying Motion Detector"
echo "========================================"
echo ""

# Set OpenCV library path (modify if your OpenCV is in a different location)
OPENCV_LIB="/usr/local/lib"

# Check if OpenCV directory exists
if [ ! -d "$OPENCV_LIB" ]; then
    echo "ERROR: OpenCV library directory not found at $OPENCV_LIB"
    echo "Please update OPENCV_LIB in this script to match your OpenCV installation"
    exit 1
fi

# Copy OpenCV shared libraries
echo "Copying OpenCV shared libraries..."
cp "$OPENCV_LIB"/libopencv_*.so.* . 2>/dev/null

if [ $? -eq 0 ]; then
    echo "[OK] OpenCV libraries copied successfully"
else
    echo "[WARNING] Could not copy some libraries"
    echo "You may need to set LD_LIBRARY_PATH or install OpenCV system-wide"
fi

# Make executable runnable
chmod +x main_motion

echo ""
echo "========================================"
echo "Deployment completed!"
echo "========================================"
echo ""
echo "To run: ./main_motion"
echo ""
