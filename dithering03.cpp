#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;
int main() {
    // Load the PNG image
    string fname  =  "wolf"; //= "yoda";
    Mat image = imread( ("C:/Users/vishn/OneDrive - Fairfax County Public Schools/CV/" + fname + ".png"));
    vector<Vec3b> uniquePixels;
    vector<int> pixelCounts;
    for (int y = 0; y < image.rows; y++) {
        for (int x = 0; x < image.cols; x++) {
            Vec3b pixel = image.at<Vec3b>(y, x);
            bool found = false;
            for (size_t i = 0; i < uniquePixels.size(); i++) {
                if (pixel == uniquePixels[i]) {
                    pixelCounts[i]++;
                    found = true;
                    break;
                }
            }
            if (!found) {
                uniquePixels.push_back(pixel);
                pixelCounts.push_back(1);
            }
        }
    }

    std::cout << "Number of unique pixels: " << uniquePixels.size() << std::endl;
    for (size_t i = 0; i < uniquePixels.size(); i++) {
        cv::Vec3b pixel = uniquePixels[i];
        int count = pixelCounts[i];
        std::cout << "Pixel (BGR): (" << static_cast<int>(pixel[0]) << ", "
                  << static_cast<int>(pixel[1]) << ", " << static_cast<int>(pixel[2])
                  << ") Percent: " << (double)count/(double)(image.rows * image.cols) * 100 << "% " << "Count: " << count << std::endl;
    }

    return 0;
}
