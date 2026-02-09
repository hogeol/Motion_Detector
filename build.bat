@echo off
REM Smart Motion Detection Security Camera - Build Script

echo ========================================
echo Building Motion Detector Project
echo ========================================
echo.

REM Setup Visual Studio environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

REM Build class-based version (main_motion.exe)
echo Compiling motion detector...
cl /EHsc /I"D:\opencv-4.10.0\build\include" /I"include" src\main_motion.cpp src\MotionDetector.cpp /link /LIBPATH:"D:\opencv-4.10.0\build\x64\vc17\lib" opencv_world4100.lib /OUT:main_motion.exe

if %ERRORLEVEL% EQU 0 (
    echo [OK] main_motion.exe compiled successfully
) else (
    echo [ERROR] Failed to compile main_motion.exe
    goto :error
)

echo.
echo ========================================
echo Build completed successfully!
echo ========================================
echo.
echo Output file: main_motion.exe
echo.
goto :end

:error
echo.
echo ========================================
echo Build failed!
echo ========================================
pause
exit /b 1

:end
pause
