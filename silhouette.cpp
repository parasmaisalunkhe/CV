//
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
//
#include <iostream>
//
using namespace std ;
using namespace cv  ;
//
Mat mainS(Mat sil)
{
   string fname ;
   //
   Mat silhouette;
   Mat image(480, 640, CV_8UC3, Scalar(255,255,255));
   //
   //fname = "teapot" ;
   //fname = "cat"  ;
   fname = "image" ;
   //
   //silhouette = imread( ("C:/Users/paras/OneDrive - Fairfax County Public Schools/CV/" + fname + ".png") ) ;
   silhouette = sil;
   RNG rng( 1640304) ;
//
// rng . state = time( NULL ) ;
    for (int i = 0; i < image.rows; i++) {
        for (int j = 0; j < image.cols / 4; j++) {
            if (rng.next() % 2 == 0){
                image.at<Vec3b>(i, j) = Vec3b(0,0,0);
                image.at<Vec3b>(i, j+160) = Vec3b(0,0,0);
               image.at<Vec3b>(i, j+320) = Vec3b(0,0,0);
                image.at<Vec3b>(i, j+480) = Vec3b(0,0,0);

            }
        }
    }
    for (int i = 0; i < silhouette.rows; i++) {
        for (int j = 0;  j< silhouette.cols; j++) {
            //if (silhouette.at<Vec3b>(i, j) == Vec3b(0,0,0)) image.at<Vec3b>(i, j+160) = Vec3b(0, 0, 0);

            if (silhouette.at<Vec3b>(i, j) == Vec3b(0,0,0))
                image.at<Vec3b>(i, j+160) =  image.at<Vec3b>(i, j+5) ;
            else
                image.at<Vec3b>(i, j+160) =  image.at<Vec3b>(i, j) ;

       }
    }
    //int linePosition1 = 640 / 4;
    //point2d sp1(linePosition1, 0), sp2(linePosition1*2, 0), sp3(linePosition1*3, 0), ep1(linePosition1, 640), ep2(linePosition1*2, 640), ep3(linePosition1*3,640);
    //line(image, sp1, ep1, Scalar(0, 0, 255), 2);
    //line(image, sp2, ep2, Scalar(0, 0, 255), 2);
    //line(image, sp3, ep3, Scalar(0, 0, 255), 2);
    //imshow("step05_string_demo.png", image);
    //waitKey(0);
    //imwrite( fname + "_demo.png" , image) ;

    return image ;
}
//
// end
//