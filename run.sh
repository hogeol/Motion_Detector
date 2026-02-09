#!/bin/bash
# Smart Motion Detection Security Camera - Run Script

echo "========================================"
echo "Running Motion Detector"
echo "========================================"
echo ""

# Set OpenCV library path (adjust if needed)
export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH

if [ -f "./main_motion" ]; then
    ./main_motion
else
    echo "Error: main_motion not found. Please run build.sh first."
    exit 1
fi

echo ""
echo "Program terminated."
