#include "../include/MotionDetector.h"
#include <iostream>
#include <thread>
#include <ctime>
#include <iomanip>
#include <sstream>

// Constructor
MotionDetector::MotionDetector() 
    : motionThreshold(25),
      minContourArea(13500),
      learningRate(0.1),
      frameCount(0),
      motionCounter(0),
      framesWithoutMotion(0),
      previousMotionArea(0),
      running(false),
      showSettingChange(false) {
    
    faceCascadePath = "data/haarcascade_frontalface_default.xml";
    eyeCascadePath = "data/haarcascade_eye.xml";
    
    // Create KNN background subtractor
    // Parameters: history=500, dist2Threshold=400.0, detectShadows=true
    bgSubtractor = createBackgroundSubtractorKNN(500, 400.0, true);
}

// Destructor
MotionDetector::~MotionDetector() {
    if (camera.isOpened()) {
        camera.release();
    }
    destroyAllWindows();
}

// Load Cascade files
bool MotionDetector::loadCascades() {
    if (!faceCascade.load(faceCascadePath)) {
        cerr << "Error: Could not load face cascade!" << endl;
        return false;
    }
    
    if (!eyeCascade.load(eyeCascadePath)) {
        cerr << "Warning: Could not load eye cascade!" << endl;
        return false;
    }
    
    cout << "Face and eye cascades loaded successfully!" << endl;
    return true;
}

// Open camera
bool MotionDetector::openCamera(int cameraIndex) {
    cout << "\nOpening camera " << cameraIndex << "..." << endl;
    
    camera.open(cameraIndex, CAP_DSHOW);
    this_thread::sleep_for(chrono::milliseconds(500));
    
    if (!camera.isOpened()) {
        camera.open(cameraIndex);
        this_thread::sleep_for(chrono::milliseconds(500));
    }
    
    if (!camera.isOpened()) {
        cerr << "Error: Could not open camera!" << endl;
        return false;
    }
    
    cout << "Camera opened successfully!" << endl;
    cout << "Resolution: " << camera.get(CAP_PROP_FRAME_WIDTH) << "x" 
         << camera.get(CAP_PROP_FRAME_HEIGHT) << endl;
    
    return true;
}

// Learn background
void MotionDetector::learnBackground() {
    cout << "\nLearning background... Please stay still for 3 seconds." << endl;
    
    // KNN will learn background automatically, but we'll feed initial frames
    // with high learning rate for faster initialization
    const int learningFrames = 100;
    for (int i = 0; i < learningFrames; i++) {
        camera >> frame;
        if (frame.empty()) {
            cerr << "Error: Could not capture frame during learning!" << endl;
            break;
        }
        
        // Apply background subtraction with high learning rate (1.0) for fast learning
        bgSubtractor->apply(frame, fgMask, 1.0);
        
        this_thread::sleep_for(chrono::milliseconds(30));
    }
    
    cout << "Background learned. Starting detection..." << endl;
}

// Initialize
bool MotionDetector::initialize(int cameraIndex) {
    cout << "=== Smart Motion Detection Security Camera ===" << endl;
    cout << "OpenCV Version: " << CV_VERSION << endl << endl;
    
    if (!loadCascades()) {
        return false;
    }
    
    if (!openCamera(cameraIndex)) {
        return false;
    }
    
    cout << "\n=== Settings ===" << endl;
    cout << "Motion Threshold: " << motionThreshold << endl;
    cout << "Min Contour Area: " << minContourArea << endl;
    
    cout << "\n=== Controls ===" << endl;
    cout << "ESC - Exit" << endl;
    cout << "R - Reset background" << endl;
    cout << "+ / - - Adjust sensitivity" << endl;
    cout << "\nStarting motion detection..." << endl;
    
    learnBackground();
    
    running = true;
    return true;
}

// Detect faces and eyes
void MotionDetector::detectFacesAndEyes(const Mat& frame, vector<Rect>& faces) {
    Mat grayForFace;
    cvtColor(frame, grayForFace, COLOR_BGR2GRAY);
    equalizeHist(grayForFace, grayForFace);
    
    vector<Rect> detectedFaces;
    // Stricter parameters to reduce false positives
    // scaleFactor: 1.05 → 1.1 (more conservative)
    // minNeighbors: 5 → 7 (requires more neighbors)
    // minSize: larger (removes small false positives)
    faceCascade.detectMultiScale(grayForFace, detectedFaces, 1.1, 7, 0, 
                                 Size(frame.cols / 4, frame.rows / 4));
    
    // Verify face aspect ratio (only normal face proportions pass)
    for (const auto& face : detectedFaces) {
        double aspectRatio = (double)face.width / face.height;
        // Faces typically have 0.75 ~ 1.3 ratio
        if (aspectRatio >= 0.75 && aspectRatio <= 1.3) {
            faces.push_back(face);
        }
    }
}

// Detect motion
bool MotionDetector::detectMotion(const Mat& grayFrame) {
    // Apply KNN background subtraction
    // Learning rate will be dynamic based on motion detection
    bgSubtractor->apply(frame, fgMask, learningRate);
    
    // Post-process foreground mask
    // Remove shadows (KNN sets shadows to gray value 127, we want only foreground)
    threshold(fgMask, thresh, 200, 255, THRESH_BINARY);
    
    // Remove noise with morphological operations
    // Close small holes and remove small objects
    Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(5, 5));
    morphologyEx(thresh, thresh, MORPH_OPEN, kernel);  // Remove noise
    morphologyEx(thresh, thresh, MORPH_CLOSE, kernel); // Fill holes
    
    dilate(thresh, thresh, Mat(), Point(-1, -1), 1);
    erode(thresh, thresh, Mat(), Point(-1, -1), 1);
    
    // Find contours
    vector<vector<Point>> contours;
    findContours(thresh, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    
    // Detect faces
    vector<Rect> faces;
    detectFacesAndEyes(frame, faces);
    
    bool motionDetected = false;
    int totalMotionArea = 0;
    int detectedPersons = 0;
    
    // Process each face (person)
    for (size_t i = 0; i < faces.size(); i++) {
        Rect face = faces[i];
        
        // Expand face area (include body region)
        Rect expandedFace = face;
        expandedFace.y = max(0, face.y - face.height / 4);
        expandedFace.height = min(frame.rows - expandedFace.y, face.height * 2);
        expandedFace.x = max(0, face.x - face.width / 4);
        expandedFace.width = min(frame.cols - expandedFace.x, (int)(face.width * 1.5));
        
        // Check for motion detection in this person's area
        bool personHasMotion = false;
        int personMotionArea = 0;
        
        for (const auto& contour : contours) {
            double area = contourArea(contour);
            
            if (area > minContourArea) {
                Rect boundRect = boundingRect(contour);
                
                // Check if motion is within person's area
                Rect intersection = expandedFace & boundRect;
                if (intersection.area() > 0) {
                    personHasMotion = true;
                    personMotionArea += area;
                    
                    // Red rectangle for motion area
                    rectangle(displayFrame, boundRect, Scalar(0, 0, 255), 2);
                }
            }
        }
        
        // Detect eyes within face
        Mat grayForFace;
        cvtColor(frame, grayForFace, COLOR_BGR2GRAY);
        Mat faceROI = grayForFace(face);
        vector<Rect> eyes;
        eyeCascade.detectMultiScale(faceROI, eyes, 1.1, 3, 0, Size(20, 20));
        
        bool eyesOpen = eyes.size() >= 2;
        
        if (personHasMotion) {
            motionDetected = true;
            totalMotionArea += personMotionArea;
            detectedPersons++;
        }
        
        drawPersonInfo(displayFrame, face, i, personHasMotion, eyesOpen);
        
        // Display face
        Scalar faceColor = personHasMotion ? Scalar(0, 0, 255) : Scalar(0, 255, 0);
        rectangle(displayFrame, face, faceColor, 3);
        
        // Display eyes
        for (size_t j = 0; j < eyes.size() && j < 2; j++) {
            Point eyeCenter(face.x + eyes[j].x + eyes[j].width / 2,
                           face.y + eyes[j].y + eyes[j].height / 2);
            int radius = cvRound((eyes[j].width + eyes[j].height) * 0.25);
            circle(displayFrame, eyeCenter, radius, Scalar(255, 255, 0), 2);
        }
    }
    
    drawUI(displayFrame, faces, motionDetected, detectedPersons, totalMotionArea);
    
    // Check if motion area changed significantly
    // If area is almost same for several frames, it means person stopped moving
    int areaChange = abs(totalMotionArea - previousMotionArea);
    if (motionDetected && areaChange < minContourArea * 0.3) {
        // Motion area hasn't changed much - person likely stopped
        // Return false to trigger faster background learning
        previousMotionArea = totalMotionArea;
        return false;
    }
    previousMotionArea = totalMotionArea;
    
    return motionDetected;
}

// Draw UI
void MotionDetector::drawUI(Mat& displayFrame, const vector<Rect>& faces, 
                            bool motionDetected, int detectedPersons, int totalMotionArea) {
    drawStatusInfo(displayFrame, motionDetected, faces.size(), detectedPersons, totalMotionArea);
    drawSensitivitySettings(displayFrame);
    drawSettingChangeNotification(displayFrame);
}

// Display status information
void MotionDetector::drawStatusInfo(Mat& displayFrame, bool motionDetected, 
                                     int peopleCount, int movingCount, int motionArea) {
    string status = motionDetected ? "PERSON MOVING!" : "Monitoring";
    Scalar statusColor = motionDetected ? Scalar(0, 0, 255) : Scalar(0, 255, 0);
    
    // Status background
    rectangle(displayFrame, Point(10, 10), Point(350, 100), Scalar(0, 0, 0), FILLED);
    rectangle(displayFrame, Point(10, 10), Point(350, 100), statusColor, 2);
    
    putText(displayFrame, status, Point(20, 35),
           FONT_HERSHEY_SIMPLEX, 0.8, statusColor, 2);
    
    string peopleInfo = "People: " + to_string(peopleCount) + 
                       " | Moving: " + to_string(movingCount);
    putText(displayFrame, peopleInfo, Point(20, 60),
           FONT_HERSHEY_SIMPLEX, 0.5, Scalar(255, 255, 255), 1);
    
    if (motionDetected) {
        string motionInfo = "Motion Area: " + to_string(motionArea);
        putText(displayFrame, motionInfo, Point(20, 85),
               FONT_HERSHEY_SIMPLEX, 0.5, Scalar(255, 255, 255), 1);
    }
}

// Display person information
void MotionDetector::drawPersonInfo(Mat& displayFrame, const Rect& face, int personIndex,
                                     bool hasMotion, bool eyesOpen) {
    string label = "Person " + to_string(personIndex + 1);
    string eyeStatus = eyesOpen ? "Eyes: OPEN" : "Eyes: CLOSED";
    string motionStatus = hasMotion ? "MOVING" : "Still";
    
    Scalar labelColor = hasMotion ? Scalar(0, 0, 255) : Scalar(0, 255, 0);
    Scalar eyeColor = eyesOpen ? Scalar(0, 255, 0) : Scalar(0, 0, 255);
    
    // Label background
    int yOffset = face.y - 70;
    if (yOffset < 0) yOffset = face.y + face.height + 20;
    
    rectangle(displayFrame, 
             Point(face.x, yOffset),
             Point(face.x + 200, yOffset + 65),
             Scalar(0, 0, 0), FILLED);
    
    // Display information
    putText(displayFrame, label, Point(face.x + 5, yOffset + 20),
           FONT_HERSHEY_SIMPLEX, 0.6, labelColor, 2);
    putText(displayFrame, eyeStatus, Point(face.x + 5, yOffset + 40),
           FONT_HERSHEY_SIMPLEX, 0.5, eyeColor, 1);
    putText(displayFrame, motionStatus, Point(face.x + 5, yOffset + 60),
           FONT_HERSHEY_SIMPLEX, 0.5, labelColor, 1);
}

// Display sensitivity settings
void MotionDetector::drawSensitivitySettings(Mat& displayFrame) {
    rectangle(displayFrame, Point(5, displayFrame.rows - 70), 
             Point(550, displayFrame.rows - 5), Scalar(0, 0, 0), FILLED);
    rectangle(displayFrame, Point(5, displayFrame.rows - 70), 
             Point(550, displayFrame.rows - 5), Scalar(100, 100, 100), 2);
    
    string thresholdInfo = "Threshold: " + to_string(motionThreshold);
    string areaInfo = "Min Area: " + to_string(minContourArea);
    
    putText(displayFrame, "=== SENSITIVITY SETTINGS ===", 
           Point(15, displayFrame.rows - 50),
           FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 255, 255), 1);
    putText(displayFrame, thresholdInfo, 
           Point(15, displayFrame.rows - 30),
           FONT_HERSHEY_SIMPLEX, 0.6, Scalar(255, 255, 255), 2);
    putText(displayFrame, areaInfo, 
           Point(15, displayFrame.rows - 10),
           FONT_HERSHEY_SIMPLEX, 0.6, Scalar(255, 255, 255), 2);
}

// Display setting change notification
void MotionDetector::drawSettingChangeNotification(Mat& displayFrame) {
    if (!showSettingChange) return;
    
    auto elapsed = chrono::duration_cast<chrono::milliseconds>(
        chrono::steady_clock::now() - settingChangeTime).count();
    
    if (elapsed >= 2000) {
        showSettingChange = false;
        return;
    }
    
    int yPos = 120;
    int xPos = displayFrame.cols / 2 - 200;
    
    // Semi-transparent background
    rectangle(displayFrame, Point(xPos - 10, yPos - 35), 
             Point(xPos + 410, yPos + 15), Scalar(0, 0, 0), FILLED);
    rectangle(displayFrame, Point(xPos - 10, yPos - 35), 
             Point(xPos + 410, yPos + 15), Scalar(0, 255, 255), 3);
    
    putText(displayFrame, settingChangeMessage, 
           Point(xPos, yPos),
           FONT_HERSHEY_SIMPLEX, 1.0, Scalar(0, 255, 255), 2);
}

// Handle key input
void MotionDetector::handleKeyInput(int key) {
    if (key == 27) {  // ESC
        cout << "\nExiting..." << endl;
        running = false;
    } else if (key == 'r' || key == 'R') {  // Reset background
        // Recreate KNN background subtractor to reset
        bgSubtractor = createBackgroundSubtractorKNN(500, 400.0, true);
        learnBackground();
        cout << "Background reset" << endl;
    } else if (key == '+' || key == '=') {  // Increase sensitivity
        motionThreshold = max(20, motionThreshold - 5);
        settingChangeMessage = "Sensitivity INCREASED (Threshold: " + 
                              to_string(motionThreshold) + ")";
        settingChangeTime = chrono::steady_clock::now();
        showSettingChange = true;
        cout << "Threshold: " << motionThreshold << " (more sensitive)" << endl;
    } else if (key == '-' || key == '_') {  // Decrease sensitivity
        motionThreshold = min(200, motionThreshold + 5);
        settingChangeMessage = "Sensitivity DECREASED (Threshold: " + 
                              to_string(motionThreshold) + ")";
        settingChangeTime = chrono::steady_clock::now();
        showSettingChange = true;
        cout << "Threshold: " << motionThreshold << " (less sensitive)" << endl;
    }
}

// Process frame
void MotionDetector::processFrame() {
    camera >> frame;
    
    if (frame.empty()) {
        cerr << "Error: Empty frame!" << endl;
        running = false;
        return;
    }
    
    // Flip horizontally
    flip(frame, frame, 1);
    displayFrame = frame.clone();
    
    // Convert to grayscale and apply blur
    cvtColor(frame, grayFrame, COLOR_BGR2GRAY);
    GaussianBlur(grayFrame, grayFrame, Size(35, 35), 0);
    
    frameCount++;
    
    // Detect motion
    bool motionDetected = detectMotion(grayFrame);
    
    if (motionDetected) {
        motionCounter++;
        framesWithoutMotion = 0;
    } else {
        framesWithoutMotion++;
    }
    
    // Continuously update background (aggressive learning rate)
    // When moving: almost no update
    // When still: very fast background learning
    double adaptiveLearningRate;
    if (motionDetected) {
        adaptiveLearningRate = 0.001;  // 0.1% - minimal update when moving
    } else {
        // Much more aggressive learning when stopped
        if (framesWithoutMotion < 2) {
            adaptiveLearningRate = 0.5;    // 50% - very fast right after motion stops
        } else if (framesWithoutMotion < 5) {
            adaptiveLearningRate = 0.7;    // 70% - even faster
        } else {
            adaptiveLearningRate = 0.9;    // 90% - extremely fast when completely still
        }
    }
    // KNN will use the adaptiveLearningRate in next frame's detectMotion
    learningRate = adaptiveLearningRate;
    
    // Display on screen
    imshow("Motion Detector - Security Camera", displayFrame);
    imshow("Motion Threshold", thresh);
}

// Run main loop
void MotionDetector::run() {
    while (running) {
        processFrame();
        
        int key = waitKey(30);
        handleKeyInput(key);
    }
    
    cout << "\nTotal motion events detected: " << motionCounter << endl;
    cout << "Program terminated successfully." << endl;
}

// 설정 메서드
void MotionDetector::setMotionThreshold(int threshold) {
    motionThreshold = threshold;
}

void MotionDetector::setMinContourArea(int area) {
    minContourArea = area;
}
