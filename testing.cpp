#include <opencv2/opencv.hpp>

using namespace cv;

void drawCircle(Mat& img, Point center, int radius, Scalar color) {
    for (int y = 0; y < img.rows; ++y) {
        for (int x = 0; x < img.cols; ++x) {
            if ((x - center.x)*(x - center.x) + (y - center.y)*(y - center.y) <= radius*radius) {
                img.at<Vec3b>(y, x) = Vec3b(color[0], color[1], color[2]);
            }
        }
    }
}

int main() {
    // Define the parameters
    Size imgSize(400, 400);     // Image size
    Point center(200, 200);     // Circle center
    int radius = 100;           // Circle radius
    Scalar color(255, 0, 0);    // Circle color (BGR format)

    // Create a black image
    Mat img(imgSize, CV_8UC3, Scalar(0, 0, 0));

    // Draw the circle
    drawCircle(img, center, radius, color);

    // Display the image
    imshow("Circle", img);
    waitKey(0);
    destroyAllWindows();

    return 0;
}
