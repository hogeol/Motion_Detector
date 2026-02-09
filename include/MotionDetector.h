#ifndef MOTION_DETECTOR_H
#define MOTION_DETECTOR_H

#include <opencv2/opencv.hpp>
#include <string>
#include <chrono>

using namespace cv;
using namespace std;

class MotionDetector {
public:
    // Constructor and destructor
    MotionDetector();
    ~MotionDetector();
    
    // Initialization and execution
    bool initialize(int cameraIndex = 2);
    void run();
    
    // Configuration methods
    void setMotionThreshold(int threshold);
    void setMinContourArea(int area);
    
    // Information queries
    int getMotionThreshold() const { return motionThreshold; }
    int getMinContourArea() const { return minContourArea; }
    
private:
    // Initialization functions
    bool loadCascades();
    bool openCamera(int cameraIndex);
    void learnBackground();
    
    // Frame processing
    void processFrame();
    bool detectMotion(const Mat& grayFrame);
    void detectFacesAndEyes(const Mat& frame, vector<Rect>& faces);
    void handleKeyInput(int key);
    
    // UI drawing
    void drawUI(Mat& displayFrame, const vector<Rect>& faces, bool motionDetected, 
                int detectedPersons, int totalMotionArea);
    void drawSensitivitySettings(Mat& displayFrame);
    void drawSettingChangeNotification(Mat& displayFrame);
    void drawPersonInfo(Mat& displayFrame, const Rect& face, int personIndex, 
                       bool hasMotion, bool eyesOpen);
    void drawStatusInfo(Mat& displayFrame, bool motionDetected, int peopleCount, 
                       int movingCount, int motionArea);
    
    // Camera
    VideoCapture camera;
    
    // Cascade classifiers
    CascadeClassifier faceCascade;
    CascadeClassifier eyeCascade;
    string faceCascadePath;
    string eyeCascadePath;
    
    // Background subtractor (KNN algorithm)
    Ptr<BackgroundSubtractorKNN> bgSubtractor;
    
    // Frame buffers
    Mat frame;
    Mat grayFrame;
    Mat fgMask;  // Foreground mask from KNN
    Mat thresh;
    Mat displayFrame;
    
    // Motion detection settings
    int motionThreshold;
    int minContourArea;
    double learningRate;
    
    // State variables
    int frameCount;
    int motionCounter;
    int framesWithoutMotion;
    int previousMotionArea;  // Track motion area changes
    bool running;
    
    // Setting change notification
    string settingChangeMessage;
    chrono::steady_clock::time_point settingChangeTime;
    bool showSettingChange;
};

#endif // MOTION_DETECTOR_H
