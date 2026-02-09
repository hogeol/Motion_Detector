@echo off
REM Deploy script - Copies OpenCV DLLs for standalone execution

echo ========================================
echo Deploying Motion Detector
echo ========================================
echo.

REM Set OpenCV path (modify if your OpenCV is in a different location)
set OPENCV_DIR=D:\opencv-4.10.0\build\x64\vc17\bin

REM Check if OpenCV directory exists
if not exist "%OPENCV_DIR%" (
    echo ERROR: OpenCV directory not found at %OPENCV_DIR%
    echo Please update OPENCV_DIR in this script to match your OpenCV installation
    pause
    exit /b 1
)

REM Copy OpenCV DLL
echo Copying OpenCV DLL...
copy /Y "%OPENCV_DIR%\opencv_world4100.dll" . >nul 2>&1

if %ERRORLEVEL% EQU 0 (
    echo [OK] opencv_world4100.dll copied successfully
) else (
    echo [ERROR] Failed to copy opencv_world4100.dll
    pause
    exit /b 1
)

echo.
echo ========================================
echo Deployment completed successfully!
echo ========================================
echo.
echo The program can now run without setting PATH environment variable.
echo Simply run: main_motion.exe
echo.
pause
