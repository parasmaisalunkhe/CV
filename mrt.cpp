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
    double x, y, dy, dx, r, t;
    
    Mat img(380, 400, CV_8UC3, Scalar(0,0,0));
    for(int i= 0; i < 1542; i++){
        int counter = 0;
        x = 200;
        y = 190;
        ifstream infile("C:/Users/HARIT/OneDrive - Fairfax County Public Schools/CV/xynumbs.txt");
        for(int j= 0; j < 101; j++){
            infile >> dx >> dy;
            if(j % 2 != 0){
                counter = abs(counter)+1;
            } else{
                counter = -counter;
            }
            r = sqrt(dx*dx + dy*dy);
            t = atan2(dy, dx);
            if (j > 0){
                t += counter * i * 2 * 3.1415926535/1541;
            }
            

            x += r * cos(t);
            y += r * sin(t);
        }
        circle(img, Point(x,y), 1, Scalar(255,255,255), 1);
    }
    cout << x << " " << y << endl;
    imshow("img", img);
    waitKey(0);
}