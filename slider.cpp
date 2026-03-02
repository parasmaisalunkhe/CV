#include <opencv2/opencv.hpp>

// Callback function for the trackbar
void onTrackbarChange(int value, void* userData) {
    // You can perform actions based on the slider value here
    // For example, display the current value
    std::cout << "Slider Value: " << value << std::endl;
}

int main() {
    // Create a window
    cv::namedWindow("Slider Window", cv::WINDOW_NORMAL);

    // Create a variable to hold the slider value
    int sliderValue = 0;

    // Create a trackbar
    cv::createTrackbar("Slider", "Slider Window", &sliderValue, 100, onTrackbarChange);

    // Display the window
    cv::imshow("Slider Window", cv::Mat::zeros(100, 100, CV_8UC3));

    // Wait for a key press
    cv::waitKey(0);

    return 0;
}
