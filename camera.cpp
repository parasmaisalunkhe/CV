
#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <stdio.h>
#include "C:\Users\HARIT\OneDrive - Fairfax County Public Schools\CV\kmeans3.cpp"
#include "C:\Users\HARIT\OneDrive - Fairfax County Public Schools\CV\silhouette.cpp"
#include "C:\Users\HARIT\OneDrive - Fairfax County Public Schools\CV\dithering.cpp"
#include "C:\Users\HARIT\OneDrive - Fairfax County Public Schools\CV\kmeans3Color.cpp"
using namespace cv;
using namespace std;
void main()
{
    VideoCapture cap;
    int apiID = cv::CAP_ANY; // 0 = autodetect default API
    cap.open(0, apiID);

    for(;;){
        
        cv::Mat frame;
        cap >> frame; // Capture a single frame
        if (!frame.empty())
        {
            //Mat grayscaleImage;
            //vector<vector<Point>> contours;
            //cvtColor(frame, grayscaleImage, COLOR_BGR2GRAY);
            //findContours(frame, grayscaleImage, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
            //imshow("camera", grayscaleImage);
            //imshow("camera color", frame);
            //imshow("camera kmeans", maink(grayscaleImage, 10));
            //Mat temp = blacknwhite(grayscaleImage, 138);
            //imshow("black and white", temp);
            //imshow("camera silhouette", mainS(temp));
            imshow("camer color mod", maincolor(frame, 3, Scalar(0,0,0)));
            //cout << "width: " << frame.cols << " height: " << frame.rows;
        }

        waitKey(1); // takes pictures every one second
    }
    cap.release();
    //return 0;
}