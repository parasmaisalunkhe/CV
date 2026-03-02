#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <tuple>
#include <cmath>
using namespace std;
using namespace cv;

void sobel(int thresholdH, int thresholdL, int t)
{
    // int threshold = 40;
    String fname = "zr_testing.png";
    Mat original = imread("C:/Users/vishn/OneDrive - Fairfax County Public Schools/CV/" + fname, IMREAD_GRAYSCALE);
    Mat grayscale = original.clone();
    Mat Sobel = grayscale.clone();
    using MyTuple = std::tuple<int, int>;

    // Define the size of the 2D array
    const int rows = grayscale.rows;
    const int cols = grayscale.cols;

    // Initialize a 2D array of tuples
    std::vector<std::vector<MyTuple>> Temp(rows, std::vector<MyTuple>(cols));
    // int t = 5;
    for (int i = 0; i < t; i++)
    {
        for (int i = 1; i < grayscale.rows - 1; i++)
        {
            for (int j = 1; j < grayscale.cols - 1; j++)
            {
                int newval = (grayscale.at<uchar>(i, j) + grayscale.at<uchar>(i, j + 1) + grayscale.at<uchar>(i + 1, j) + grayscale.at<uchar>(i, j - 1) + grayscale.at<uchar>(i - 1, j) + grayscale.at<uchar>(i - 1, j + 1) + grayscale.at<uchar>(i - 1, j - 1) + grayscale.at<uchar>(i + 1, j - 1) + grayscale.at<uchar>(i + 1, j + 1)) / 9;
                grayscale.at<uchar>(i, j) = newval;
            }
        }
    }
    imshow("blurred", grayscale);
    // waitKey(0);
    for (int i = 1; i < grayscale.rows - 1; i++)
    {
        for (int j = 1; j < grayscale.cols - 1; j++)
        {
            int p1 = grayscale.at<uchar>(i - 1, j - 1);
            int p2 = grayscale.at<uchar>(i, j - 1);
            int p3 = grayscale.at<uchar>(i + 1, j - 1);
            int p4 = grayscale.at<uchar>(i - 1, j);
            int p5 = grayscale.at<uchar>(i, j);
            int p6 = grayscale.at<uchar>(i + 1, j);
            int p7 = grayscale.at<uchar>(i - 1, j + 1);
            int p8 = grayscale.at<uchar>(i, j + 1);
            int p9 = grayscale.at<uchar>(i + 1, j + 1);

            int totalx = abs(-1 * p1 + 0 * p2 + 1 * p3 + -2 * p4 + 0 * p5 + 2 * p6 + -1 * p7 + 0 * p8 + 1 * p9);
            int totaly = abs(-1 * p1 + -2 * p2 + -1 * p3 + 0 * p4 + 0 * p5 + 0 * p6 + 1 * p7 + 2 * p8 + 1 * p9);
            Temp[i][j] = make_tuple(totalx, totaly);
            if (totalx + totaly < thresholdH && totalx + totaly > thresholdL)
            {
                Sobel.at<uchar>(i, j) = 0;
            }
            else
            {
                Sobel.at<uchar>(i, j) = 255;
            }
        }

        // for(int i = 1; i < grayscale.rows; i++){
        //     for(int j = 1; j < grayscale.cols; j++){
        //         int xT, yT;
        //         xT = get<0>(Temp[i][j]);
        //         yT = get<1>(Temp[i][j]);
        //         int center = xT + yT;
        //         double theta = atan2(yT, xT) * 180/3.14159265358979323846;
        //         theta += 90;
        //         double distance1 = abs(0- theta);
        //         double distance2 = abs(45-theta);
        //         double distance3 = abs(90-theta);
        //         double distance4 = abs(135-theta);
        //         double distance5 = abs(180-theta);
        //         double distance6 = abs(225-theta);
        //         double distance7 = abs(270-theta);
        //         double distance8 = abs(315-theta);
        //         double distance9 = abs(360-theta);
        //         int min = std::min({distance1, distance2, distance3, distance4, distance5, distance6, distance7, distance8, distance9});
        //         if(min == distance1 || min == distance5 || min == distance9){
        //             if(!(get<0>(Temp[i-1][j]) + get<1>(Temp[i-1][j]) < center && center > get<0>(Temp[i+1][j]) + get<1>(Temp[i+1][j]))){
        //                 Sobel.at<uchar>(i,j) = 255;
        //             }
        //         }
        //         if(min == distance2 || min == distance6){
        //             if(!(get<0>(Temp[i-1][j+1]) + get<1>(Temp[i-1][j+1]) < center && center > get<0>(Temp[i+1][j-1]) + get<1>(Temp[i+1][j-1]))){
        //                 Sobel.at<uchar>(i,j) = 255;
        //             }
        //         }
        //         if(min == distance4 || min == distance8){
        //             if(!(get<0>(Temp[i+1][j+1]) + get<1>(Temp[i+1][j+1]) < center && center > get<0>(Temp[i-1][j-1]) + get<1>(Temp[i-1][j-1]))){
        //                 Sobel.at<uchar>(i,j) = 255;
        //             }
        //         }
        //         if(min == distance3 || min == distance5){
        //             if(!(get<0>(Temp[i][j+1]) + get<1>(Temp[i][j+1]) < center && center > get<0>(Temp[i][j-1]) + get<1>(Temp[i][j-1]))){
        //                 Sobel.at<uchar>(i,j) = 255;
        //             }
        //         }
        //     }
        // }

        imshow("Sobel applied", Sobel);

        imwrite("Canny " + fname  , Sobel);
        // waitKey(0);
        // destroyAllWindows();
    }
}
    int one = 0;
    int two = 0;
    int three = 0;
    void onTrackbarChange1(int value, void *userData)
    {
        one = value;
        sobel(one, two, three);
    }
    void onTrackbarChange2(int value, void *userData)
    {
        two = value;
        sobel(one, two, three);
    }
    void onTrackbarChange3(int value, void *userData)
    {
        three = value;
        sobel(one, two, three);
    }
    void main()
    {
        // for(int i = 0; i < 150; i++){
        //     sobel(i, 1);
        //     waitKey(1);
        // }
        // sobel(60, 5);
        sobel(60, 40, 5);
        // imwrite()
        // int sliderValue = 0;
        // int sliderValue2 = 0;
        // namedWindow("Sliders", WINDOW_NORMAL);
        // createTrackbar("ThresholdH", "Sliders", &sliderValue, 100, onTrackbarChange1);
        // createTrackbar("ThresholdL", "Sliders", &sliderValue, 100, onTrackbarChange2);
        // createTrackbar("Blur", "Sliders", &sliderValue2, 100, onTrackbarChange3);
        // // cout << one << ", " << two << endl;
        // imshow("Sliders", Mat::zeros(100, 100, CV_8UC3));
        waitKey(0);
    }
