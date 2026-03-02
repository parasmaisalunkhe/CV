#include <opencv2/opencv.hpp>
#include <iostream>
#include <cstdlib> 
#include <ctime> 
using namespace cv;
using namespace std;

int main() {
    Mat image = imread("C:/Users/HARIT/OneDrive - Fairfax County Public Schools/CV/penny_quarter.png", IMREAD_COLOR);
    imshow("image", image);
    Mat gray;
    cvtColor(image, gray, COLOR_BGR2GRAY);
    GaussianBlur(gray, gray, Size(5, 5), 2, 2);
    RNG rng(1604);
    vector<Vec3f> circles;
    HoughCircles(gray, circles, HOUGH_GRADIENT, 1, gray.rows / 8, 250, 40, 50, 150);
    Mat modifiedImage(image.size(), image.type(), Scalar(255, 255, 255));
    for (size_t i = 0; i < circles.size(); i++) {
        Point center(cvRound(circles[i][0]), cvRound(circles[i][1]));
        int radius = cvRound(circles[i][2]);
        Rect roi(center.x - radius, center.y - radius, 2 * radius, 2 * radius);
        imshow("ROI", image(roi));
        waitKey(0); 
        int x = rng.uniform(0, image.cols);
        int y = rng.uniform(0, image.rows);
        cout << x << " " << y << endl;
        image(roi).copyTo(modifiedImage(cv::Rect(x,y,image(roi).cols, image(roi).rows)));
    }
    imwrite("coins.jpg", modifiedImage);
    imshow("test", modifiedImage);
    waitKey(0);
    return 0;
}