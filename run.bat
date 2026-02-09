@echo off
REM Smart Motion Detection Security Camera - Run Script

echo ========================================
echo Running Motion Detector
echo ========================================
echo.
set PATH=D:\opencv-4.10.0\build\x64\vc17\bin;%PATH%
main_motion.exe

echo.
echo Program terminated.
pause
