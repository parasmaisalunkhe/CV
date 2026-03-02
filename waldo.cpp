//
// March 2024
//
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
//
#include <iostream>
//
using namespace std ;
using namespace cv ;
#include <chrono>
using namespace std::chrono;
auto start = std::chrono::high_resolution_clock::now();
//
int main( int argc, char* argv[] ){
    Mat pic = imread("C://Users//HARIT//OneDrive - Fairfax County Public Schools//CV//scene.png" ) ;
    Mat tmp = imread("C://Users//HARIT//OneDrive - Fairfax County Public Schools//CV//waldo.png" , IMREAD_UNCHANGED );
    int leastScore = std::numeric_limits<int>::max();
    int startx = 0;
    int starty = 0;
    for( int r = 0 ; r < pic.rows - tmp.rows + 1; r+=1 ){
        for( int c = tmp.cols ; c < pic.cols - tmp.cols + 1; c+=1){
            int total = 0;
            for (int i = 0; i < tmp.rows; i++){
                for (int j = 0; j < tmp.cols; j++){
                    // cout << j - C << " " << i - R << endl;
                    Vec4b Tp1 = tmp.at<Vec4b>(i, j);
                    Vec3b Tp2 = pic.at<Vec3b>(i + r,j + c);
                    if (Tp1[3] != 0)
                    {
                    total += (Tp2[0] - Tp1[0]) * (Tp2[0] - Tp1[0]) + (Tp2[1] - Tp1[1]) * (Tp2[1] - Tp1[1]) + (Tp2[2] - Tp1[2]) * (Tp2[2] - Tp1[2]);
                    }
                }
            }
            int Score = total;
            if(Score < leastScore){
                leastScore = Score;
                startx = r;
                starty = c;
            }
            
        }
    }
    Point pt1(startx, starty);
    Point pt2(startx + tmp.cols, starty + tmp.rows);
    cout << pt1 << " " << pt2 << endl;
    rectangle(pic, pt1, pt2, cv::Scalar(0, 0, 0), 3);
    rectangle(pic, Point(starty, startx), Point(starty + tmp.rows, startx + tmp.cols), Scalar(0,0,0), 3);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    double seconds = duration.count();
    std::cout << "Time taken: " << seconds << " seconds" << std::endl;
    imshow("pic", pic);
    imwrite("waldo.png", pic);
    waitKey(0);
    destroyAllWindows();
    //
    // calcluate SUM[(pic-tmp)**2]
    //
    //
    // find (r,c) that minimizes a[r][c]
    //
    // draw a green rectangle, size of tmp, upper-left corner at (r,c)
    //
    return 0;
}