#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
using namespace cv;
int main(){
    string fname  =  "tiger"; //= "yoda";
    Mat inputImage = imread("C:/Users/vishn/OneDrive - Fairfax County Public Schools/CV/" + fname + ".png");
    Mat data = imread("C:/Users/vishn/OneDrive - Fairfax County Public Schools/CV/blue_noise.pgm");
    int blackpix = 0;
    for (int row = 0; row < inputImage.rows; ++row) {
        for (int col = 0; col < inputImage.cols; ++col) {
            if (inputImage.at<Vec3b>(row,col)[0] < data.at<Vec3b>(row%64, col%64)[0]) {
                inputImage.at<Vec3b>(row, col) = Vec3b(0,0,0); 
                blackpix++;
            } else {
                inputImage.at<Vec3b>(row, col) = Vec3b(255,255,255); // Set pixel to 255
            }
        }
    }
    imshow(fname + " image", inputImage);
    waitKey(0);
    imwrite(fname + ".png", inputImage);
    printf("Black Pixels: %f \n", (double)blackpix/(double)(inputImage.rows*inputImage.cols));
    printf("White Pixels: %f \n", ((double)(inputImage.rows*inputImage.cols) - blackpix)/(double)(inputImage.rows*inputImage.cols));
}