#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <algorithm>
#include <opencv2/opencv.hpp>   
#include <iostream>
#include <stdio.h> 
#include <cmath>
#include <iomanip>
#include <tuple>
#include "C:\Users\vishn\OneDrive - Fairfax County Public Schools\CV\kmeans3Color.cpp"
using namespace std;
using namespace cv;


int main(){
    Mat read = imread("C:/Users/vishn/OneDrive - Fairfax County Public Schools/CV/SetImage.jpg", IMREAD_UNCHANGED);
    // Scalar lowerBound(48, 91, 128); // Lower bound for brown and similar shades
    // Scalar upperBound(107, 148, 180);
    // Mat mask;
    // inRange(image, lowerBound, upperBound, mask);
    // image.setTo(Scalar(255, 255, 255), mask);
    vector<Vec3b> Color = {Vec3b(0, 0, 173), Vec3b(41,104,0), Vec3b(79,1,43), Vec3b(255,255,255), Vec3b(0, 51, 102)};
    tuple<Mat, vector<Vec3b>> result = maincolor(read, 5, Color);
    Mat image = get<0>(result);
    vector<Vec3b> newCols = get<1>(result);
    resize(image, image, Size(), 0.3, 0.3);
    imshow("kmeans", image);
    waitKey(0);
    Scalar lowerRedBound(0, 0, 100);  // Lower bound for red color (Blue: 0, Green: 0, Red: 100)
    Scalar upperRedBound(50, 50, 255); // Upper bound for red color (Blue: 50, Green: 50, Red: 255)
    Scalar lowerPurpleBound(30, 0, 0);  // Lower bound for purple
    Scalar upperPurpleBound(90, 100, 100);  // Upper bound for purple
    Scalar lowerGreenBound(0, 100, 0);  
    Scalar upperGreenBound(50, 255, 50); 
  
    Mat mask_red, mask_purple, mask_green, maskcomb, tem2;
    vector<vector<Point>> allcontours, allfiltered;
    vector<int> filteredContourIndices;
    vector<Vec4i> hierarchy;
    inRange(image, lowerRedBound, upperRedBound, mask_red);
    inRange(image, lowerPurpleBound, upperPurpleBound, mask_purple);
    inRange(image, lowerGreenBound, upperGreenBound, mask_green);
    bitwise_or(mask_purple, mask_red, maskcomb);
    bitwise_or(mask_green, maskcomb, maskcomb);
    // imshow("total", maskcomb);
    // waitKey(0);
    findContours(maskcomb, allcontours, hierarchy,  RETR_TREE, CHAIN_APPROX_SIMPLE);
    //drawContours(image, allcontours, -1, Scalar(0,0,0), 2);
        //squigule - 0.52 to 0.57
        //diamond - 0.54
        //oval - 0.7
        // double temp = (4 * 3.141592 * contourArea(contour))/pow(arcLength(contour, true) , 2);
    map<int, vector<vector<Point>>> groupedContours;
    // for (int i = 0; i < contours.size(); i++) {
    //     //cout << "area: " << rectangle.area() << endl;
    //     if ( contour.size() > 13 && rectangle.area() > 10 ) {
    //         allfiltered.push_back(contour);
    //         filteredContourIndices.push_back(i);
    //     }

    // }
    // for (const auto& pair : groupedContours) {
    //     for(vector<Point> temp : pair.second) {
    //         Rect tmp = boundingRect(temp);
    //         rectangle(image, tmp, Scalar(0,0,0), 2);
    //         cout << "size: " << temp.size() <<", " << "area: " << tmp.area() << endl;
    //         imshow("Image: ", image);
    //         waitKey(0);
        
    //     }
    // }
    std::vector<std::vector<cv::Point>> parentContours;
    for (int i = 0; i < allcontours.size() ; i++) {
        if (hierarchy[i][3] == -1) {
            parentContours.push_back(allcontours[i]);
        }
    }

    for (vector<Point> temmp : parentContours){
        Rect tmp = boundingRect(temmp);
        rectangle(image, tmp, Scalar(0,0,255), 2);
    }
    // for(int x = 0; x < newCols.size(); x++){
    //     cout << newCols[x] << endl;
    // }
    imshow("test", image);
    waitKey(0);
    imwrite("All contours.jpg", image);
    // for(Vec4i temp : hierarchy){
    //     cout << "Vec4i Val: " << temp << endl;
    // }
    // cout << "parents : " << parentContours.size() << endl;
}
    
