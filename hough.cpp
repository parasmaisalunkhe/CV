#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>  
#include <cmath>
using namespace std;
using namespace cv;

int main(){
    String fname = "zr_testing.png";
    Mat original = imread("C:/Users/Parasmai/OneDrive - Fairfax County Public Schools/CV/"+ fname, IMREAD_GRAYSCALE);
    Mat grayscale = original.clone();
    Mat fImg = grayscale.clone();
    Mat newImg;
    const int rows = grayscale.rows;
    const int cols = grayscale.cols;
    vector<vector<double>> Angles(rows, vector<double>(cols));
    vector<vector<int>> Votes(rows, vector<int>(cols));
    for(int i = 1; i < grayscale.rows-1; i++){ 
        for(int j = 1; j< grayscale.cols-1; j++){
            int p1 = grayscale.at<uchar>(i-1, j-1);
            int p2 = grayscale.at<uchar>(i, j-1);
            int p3 = grayscale.at<uchar>(i+1,j-1);
            int p4 = grayscale.at<uchar>(i-1, j);
            int p5 = grayscale.at<uchar>(i, j);
            int p6 = grayscale.at<uchar>(i+1, j);
            int p7 = grayscale.at<uchar>(i-1, j +1);
            int p8 = grayscale.at<uchar>(i, j + 1);
            int p9 = grayscale.at<uchar>(i+1, j + 1);

            int totalx = abs(-1 * p1 + 0 * p2 + 1 * p3 + -2 * p4 + 0 * p5 + 2 * p6 + -1 * p7 + 0 * p8 + 1 * p9);
            int totaly = abs(-1 * p1 + -2 * p2 + -1 * p3 + 0 * p4 + 0 * p5 + 0 * p6 + 1 * p7 + 2 * p8 + 1 * p9);
            Angles[i][j] = (atan2(totaly, totalx));
            Votes[i][j] = 0;
        }
    }
    Canny(grayscale, newImg, 50, 150);
    imshow("test", newImg);
    waitKey(0);
    int maxCount = -1;
    for(int i = 0; i < newImg.rows; i++){
        for(int j = 0; j < newImg.cols; j++){
            if(newImg.at<uchar>(i,j) == 255){
                double theta = Angles[i][j]; 
                double r = 0;
                int newX = i + r * cos(theta);
                int newY = j + r * sin(theta);
                int newX2 = i - r * cos(theta);
                int newY2 = j - r * sin(theta);
                while(newX < newImg.rows && newY < newImg.cols && newX >= 0 && newY >= 0){
                    Votes[newX][newY]++;
                    if (Votes[newX][newY] > maxCount){
                        maxCount = Votes[newX][newY];
                    }
                    newX = i + r * cos(theta);
                    newY = j + r * sin(theta);
                    r += 0.1;  
                }
                r = 0;
                while(newX2 < newImg.rows && newY2 < newImg.cols && newX2 >= 0 && newY2 >= 0){
                    if (Votes[newX2][newY2] > maxCount){
                        maxCount = Votes[newX2][newY2];
                    }
                    Votes[newX2][newY2]++;
                    newX2 = i - r * cos(theta);
                    newY2 = j - r * sin(theta);
                    r += 0.1;    
                }
                r = 0;
                newX = i + r * cos(theta);
                newY = j + r * sin(theta);
                newX2 = i - r * cos(theta);
                newY2 = j - r * sin(theta);
                while(newX < newImg.rows && newY2 < newImg.cols && newX >= 0 && newY2 >= 0){
                    if (Votes[newX][newY2] > maxCount){
                        maxCount = Votes[newX][newY2];
                    }
                    Votes[newX][newY2]++;
                    newX = i + r * cos(theta);
                    newY2 = j - r * sin(theta);
                    r += 0.1;
                }
                r = 0;
                while(newX2 < newImg.rows && newY < newImg.cols && newX2 >= 0 && newY >= 0){
                    if (Votes[newX2][newY] > maxCount){
                        maxCount = Votes[newX2][newY];
                    }
                    Votes[newX2][newY]++;
                    newX2 = i - r * cos(theta);
                    newY = j + r * sin(theta);
                    r += 0.1;
                }

            }
        }
    }
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            fImg.at<uchar>(i,j) = 255-(255 * Votes[i][j])/maxCount;
        }    
    }
    imshow("Final image",fImg);
    waitKey(0);
}