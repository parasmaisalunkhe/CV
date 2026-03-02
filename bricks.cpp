#include <opencv2/opencv.hpp>

using namespace cv;
using namespace std;
int main(){
    Size imgSize(1200, 500);
    Mat img(imgSize, CV_8UC3, Scalar(128, 128, 128));
    int brick = 1;
    int width = 70;
    int height = 50;
    for(int i = 2; i < img.rows; i += height + 2){
        for(int j = 0; j < img.cols; j++){
            
        }
    }
    imshow("test", img);
    waitKey(0);
}