#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
//
using namespace cv;
using namespace std;
#include <iostream>
#include <chrono>
using namespace std::chrono;
auto start = std::chrono::high_resolution_clock::now();
int main(){
  Mat scene = imread("C://Users//HARIT//OneDrive - Fairfax County Public Schools//CV//scene.png",IMREAD_UNCHANGED ) ;
  Mat waldoRGBA = imread("C://Users//HARIT//OneDrive - Fairfax County Public Schools//CV//waldo.png" , IMREAD_UNCHANGED );
  Mat raw = imread("C://Users//HARIT//OneDrive - Fairfax County Public Schools//CV//scene.png", IMREAD_GRAYSCALE );
  Mat waldo, mask;
  vector<Mat> channels;
  split(waldoRGBA, channels);
  mask = channels[3];
  cvtColor(waldoRGBA, waldo, COLOR_BGRA2GRAY);
  Mat result;
  matchTemplate(raw, waldo, result, TM_SQDIFF_NORMED, mask);
  double maxval, minval;
  Point maxLoc, minLoc;
  minMaxLoc(result, &minval, &maxval, &minLoc, &maxLoc);
  cout << minLoc << endl;
  // rectangle(scene, Point(maxLoc.x + result.cols), Point(maxLoc.y + result.rows), Scalar(255, 0, 255), 4);
  rectangle(scene, Point(minLoc.x,minLoc.y),Point(minLoc.x + waldoRGBA.cols,minLoc.y + waldoRGBA.rows), Scalar(255, 0, 255), 4);
  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> duration = end - start;
  double seconds = duration.count();
  std::cout << "Time taken: " << seconds << " seconds" << std::endl;
  imshow("result", scene);
  imwrite("waldoCV.png", scene);
  waitKey(0);
}