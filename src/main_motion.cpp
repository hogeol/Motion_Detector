#include "../include/MotionDetector.h"
#include <iostream>

using namespace std;

int main() {
    // Create MotionDetector object
    MotionDetector detector;
    
    // Select camera
    cout << "Select camera index (0=built-in, 1=external, 2=external 2) [default: 2]: ";
    int cameraIndex = 2;
    
    string input;
    getline(cin, input);
    if (!input.empty()) {
        cameraIndex = stoi(input);
    }
    
    // Initialize
    if (!detector.initialize(cameraIndex)) {
        cerr << "Failed to initialize motion detector!" << endl;
        return -1;
    }
    
    // Run
    detector.run();
    
    return 0;
}
