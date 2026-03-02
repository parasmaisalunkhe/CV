//
// May 2024
//
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
//
#include <opencv2/dnn/dnn.hpp> /* ******************* */
//
#include <iostream>
//
using namespace std ;
using namespace cv ;
//
using namespace dnn ;
//
//
//
int main( int argc, char* argv[] ){
    Net nn = readNetFromONNX( "C://Users//HARIT//OneDrive - Fairfax County Public Schools//CV//lenet.onnx" ) ;
    //
    //
    //
    Mat img = imread( "C://Users//HARIT//OneDrive - Fairfax County Public Schools//CV//digits.png" ) ;
    //
    cvtColor( img , img , COLOR_BGR2GRAY ) ;
    //
    // //
    // //
    // int sizetemp = 18;
    // int incrementx = 1;
    // int incrementy = 1;
    // for(int i = sizetemp; i < img.cols; i+=sizetemp + 2){
    //     for(int j = sizetemp; j < img.rows; j+=sizetemp + 2){
    //         Mat tmp(sizetemp, sizetemp, CV_8UC3, Scalar(0,0,0));
    //         for(int x = j - sizetemp * incrementx ; x < j - sizetemp * (incrementx - 1); x++){
    //             for(int y = i - sizetemp * incrementy; y < i - sizetemp * (incrementy - 1); y++){  
    //                 tmp.at<Vec3b>(x,y) = img.at<Vec3b>(x + sizetemp * (incrementx - 1),y + sizetemp * (incrementy - 1));
    //                 cout << x << " " << y << " " << img.at<Vec3b>(x,y)<< " " << x+ sizetemp * (incrementx - 1) << " " << y + sizetemp * (incrementy - 1) << endl;
    //             }
    //             imshow("tmp", tmp);
    //             waitKey(0);
    //         }
    //         incrementx++;
    //     }
    //     incrementx = 0;
    //     incrementy++;
    Mat blob = blobFromImage( img , 1.0 , Size( 28 , 28 ) ) ;
    // //
    // imshow("blob", blob);
    // waitKey(0);
    nn . setInput( blob ) ;
    //
    Mat p = nn . forward() ;
    //
    //
    //
    for( int j = 0 ; j < 10 ; j++ )
    {
        cout << j << " " << p . at< float > ( 0 , j ) << endl ;
    }

    // //
    // //
    // //
    return 0;
}
//
// end
//
// 0 -1.29173
// 1 -37.7373
// 2 -14.1875
// 3 -40.2945
// 4 24.9275
// 5 3.26107
// 6 -20.963
// 7 16.2836
// 8 7.30168
// 9 64.0996
//
/* ******************* */