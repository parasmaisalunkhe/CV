#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;
int main() {
    RNG rng(1640304);
    Mat image(480, 640, CV_8UC3, Scalar(255,255,255));
    int blackpix = 0;
    for (int i = 0; i < image.rows; ++i) {
        for (int j = 0; j < image.cols; ++j) {
            if (rng.next() % 2 == 0){
                image.at<Vec3b>(i, j) = Vec3b(0,0,0);
                blackpix++;
            }
        }
    }
    printf("Black Pixels: %f \n", (double)blackpix/(double)(480*640));
    printf("White Pixels: %f \n", ((double)(480*640) - blackpix)/(double)(480*640));
    int linePosition1 = 640 / 4;
    Point2d sp1(linePosition1, 0), sp2(linePosition1*2, 0), sp3(linePosition1*3, 0), ep1(linePosition1, 640), ep2(linePosition1*2, 640), ep3(linePosition1*3,640);
    line(image, sp1, ep1, Scalar(0, 0, 255), 2);
    line(image, sp2, ep2, Scalar(0, 0, 255), 2);
    line(image, sp3, ep3, Scalar(0, 0, 255), 2);
    imwrite("dots.jpg", image);
    imshow("random dots.jpg", image);
    waitKey(0);
    return 0;
}
