#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <fstream>
#include <cmath>
//
using namespace std;
using namespace cv;
#include <iostream>
int main(int argc, char* argv[]){
    Mat img(380, 400, CV_8UC3, Scalar(255,255,255));
    double centerx = 200;
    double centery = 190;
    ifstream infile("C:/Users/HARIT/OneDrive - Fairfax County Public Schools/CV/xynumbs.txt");
    double a;
    double b;
    while (infile >> a >> b) {
        line(img, Point(centerx + a, centery + b), Point(centerx, centery), Scalar(255,0,0), 1);
        circle(img, Point(centerx, centery), sqrt((a*a) + (b*b)), Scalar(0,255,0), 2);
        centerx += a;
        centery += b;
         // process pair (a,b) 
    }
    cout << centerx << " " << centery << endl;
    imshow("image", img);
    imwrite("circles.jpg", img);
    waitKey(0);
}