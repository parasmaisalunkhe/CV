#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;
using namespace cv;

class Obj
{
private:
    int myValue;
    int myCount;
    vector<int> colors;
    int OriginalPix = 0;

public:
    Obj()
    {
        myValue = 0;
        myCount = 0;
        OriginalPix = 0;
    }
    Obj(int value)
    {
        myValue = value;
        myCount = 0;
        OriginalPix = 0;
    }

    ~Obj()
    {
        // called de-structor
    }
    void addColor(int color)
    {
        colors.push_back(color);
    }
    vector<int> getColors()
    {
        return colors;
    }
    int getValue()
    {
        return myValue;
    }
    void setValue(int value)
    {
        myValue = value;
    }
    int getCount()
    {
        return myCount;
    }
    void setCount(int c)
    {
        myCount = c;
    }
    int distance(int v)
    {
        int dv = myValue - v;
        return dv * dv;
    }
    void setOriginalPixCount(int v){
        OriginalPix = v;
    }
    int getOriginalPixCount(){
        return OriginalPix;
    }
};
Mat maink(Mat img, int k)
{
    auto start = std::chrono::high_resolution_clock::now();
    String fname = "vader";
    //Mat img = imread("C:/Users/vishn/OneDrive - Fairfax County Public Schools/CV/" + fname + ".png", IMREAD_UNCHANGED);
    Obj array[3];
    int step = 1;
    if( img . channels() == 3 ) cvtColor( img , img , COLOR_BGR2GRAY ) ;
    
    //cout << img . channels() << endl ;
    Mat imgCopy = img.clone();
    // array[0] = Obj(42);
    // array[1] = Obj(127);
    // array[2] = Obj(212);
    array[0] = Obj(0);
    array[1] = Obj(128);
    array[2] = Obj(256);
    for (int i = 0; i < k; i++)
    {
        for (int i = 0; i < img.rows; i++)
        {
            for (int j = 0; j < img.cols; j++)
            {
                int pixel = img.at<uchar>(i, j);
                int _1stDist = array[0].distance(pixel);
                int _2ndDist = array[1].distance(pixel);
                int _3rdDist = array[2].distance(pixel);
                int min = std::min({_1stDist, _2ndDist, _3rdDist});
                if (min == _1stDist)
                {
                    array[0].addColor(pixel);
                    imgCopy.at<uchar>(i,j) = array[0].getValue();
                    array[0].setCount(array[0].getCount() + 1);
                }
                if(min == _2ndDist)
                {
                    array[1].addColor(pixel);
                    imgCopy.at<uchar>(i,j) = array[1].getValue();
                    array[1].setCount(array[1].getCount() + 1);
                }
                if(min == _3rdDist)
                {
                    array[2].addColor(pixel);
                    imgCopy.at<uchar>(i,j) = array[2].getValue();
                    array[2].setCount(array[2].getCount() + 1);
                }
            }
        }
        for(int i = 0; i < sizeof(array)/sizeof(array[0]) - 1; i++){
            array[i].setOriginalPixCount(array[i].getCount());
        }
        // int count = 0;
        // for (Obj object : array){
        //     std::cout << object.getValue() << " " << (double)object.getCount() / (double)(img.rows * img.cols) << "\n";
        //     count += abs(object.getOriginalPixCount() - object.getCount());
        // }
        // cout << "movers: " << (img.rows * img.cols) - count << "\n";
        // cout << "steps: " << step << "\n";
        // cout << "\n";
        // step++;
        for (int i = 0; i < sizeof(array)/sizeof(array[0]); i++)
        {
            int allColors = 0;
            for (int i : array[i].getColors())
            {
                allColors += i;
            }
            array[i] = Obj(allColors / array[i].getCount());
        }
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> duration = end - start;
        //std::cout << "Program execution time: " << duration.count() << " seconds" << std::endl;
        //imshow("new image", imgCopy);
        //imshow("original image", img);
        //waitKey(0);
    }
    //imwrite("Grayed " + fname + ".png", imgCopy);
    return imgCopy;
}
