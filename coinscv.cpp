#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
using namespace cv;
using namespace std;
#include <iostream>
#include <chrono>
using namespace std::chrono;

// coins_NOT_in_a_grid\case0000.png
int main(){
  for(int i = 0; i < 100; i++){
    auto start = std::chrono::high_resolution_clock::now();
    String ending = std::to_string(i);
    if(ending.length() == 1){
      ending = "0" + ending;
    }
    String temp= "C://Users//HARIT//OneDrive - Fairfax County Public Schools//CV//coins_in_a_grid//case00" + ending + ".png";
    Mat allCoins = imread(temp, IMREAD_UNCHANGED);
    Mat allCoinsG = imread(temp, IMREAD_GRAYSCALE);
    Mat result = imread(temp, IMREAD_UNCHANGED);
    for(int i = 1; i <= 8; i++){
      Mat coin = imread("C://Users//HARIT//OneDrive - Fairfax County Public Schools//CV//coin_templates//templ00" + std::to_string(i) + ".png", IMREAD_UNCHANGED);
      Mat coinG, mask, rslt;
      cvtColor(coin, coinG, COLOR_BGRA2GRAY);
      vector<Mat> channels;
      split(coin, channels);
      mask = channels[3];
      matchTemplate(allCoinsG, coinG, rslt, TM_CCOEFF_NORMED, mask);
      double threshold = 0.9;
      for (int i = 0; i < rslt.rows; i++) {
          for (int j = 0; j < rslt.cols; j++) {
              if (rslt.at<float>(i, j) >= threshold && rslt.at<float>(i,j) <= 1) {
                  // cout << i << " " << j << " " << rslt.at<float>(i,j) << endl;
                  rectangle(result, Point(j, i), Point(j + coin.cols, i + coin.rows), Scalar(0, 0, 255), 2);
              }
          }
      }
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    double seconds = duration.count();
    std::cout << "Time taken: " << seconds << " seconds" << std::endl;
    cv::imshow("result", result);
  //   imwrite("waldoCV.png", result);
    cv::waitKey(10);
  }
}