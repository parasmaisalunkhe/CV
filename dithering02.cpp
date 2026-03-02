#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <iostream>
#include <fstream>

using namespace std;
using namespace cv;


int main( int argc , char* argv[] ){
    string fname  =  "tiger"; //= "yoda";
    Mat inputImage = imread( ("C:/Users/vishn/OneDrive - Fairfax County Public Schools/CV/" + fname + ".png"));
    Mat pbmImage = inputImage.clone(); // Create a copy of the input image
    RNG rng(1640304);
    int value = rng.next()%255;
    printf("Random Value: %d\n", value);
    Scalar comparisonScalar(value, value, value);
    // Check if each channel of the pixel is less than the corresponding channel of the scalar
    int blackpix = 0;
    for (int row = 0; row < pbmImage.rows; ++row) {
        for (int col = 0; col < pbmImage.cols; ++col) {
            Vec3b pixelValue = pbmImage.at<Vec3b>(row, col);
        if (pixelValue[0] < comparisonScalar[0] && // Blue channel
            pixelValue[1] < comparisonScalar[1] && // Green channel
            pixelValue[2] < comparisonScalar[2]) {
                pbmImage.at<Vec3b>(row, col) = 0; // Set pixel to 0
                blackpix++;
            } else {
                pbmImage.at<Vec3b>(row, col) = Vec3b(255,255,255); // Set pixel to 255
            }
        }
    }
    printf("Black Pixels: %f \n", (double)blackpix/(double)(pbmImage.rows*pbmImage.cols));
    printf("White Pixels: %f \n", ((double)(pbmImage.rows*pbmImage.cols) - blackpix)/(double)(pbmImage.rows*pbmImage.cols));
    cvtColor(pbmImage, pbmImage, COLOR_BGR2GRAY);
    // Save the PBM image to a file (you can change the file name)
    // Show the PBM image
    namedWindow("PBM Image", WINDOW_NORMAL);
    imshow("PBM Image", pbmImage);
    imwrite(fname + ".pbm", pbmImage);
    waitKey(0);

    // ofstream outputFile(fname + ".txt");
    // for (int row = 0; row < pbmImage.rows; row++) {
    //     for (int col = 0; col < pbmImage.cols; col++) {
    //         int pixelValue = static_cast<int>(pbmImage.at<uchar>(row, col));
    //         if(pixelValue == 255){
    //             outputFile << "1" << " ";
    //         }else{
    //             outputFile << pixelValue << " ";
    //         }
    //     }
    //     outputFile << "\n";
    // }
    // outputFile.close();
    return 0;

}
