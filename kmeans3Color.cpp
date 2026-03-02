#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <tuple>
using namespace std;
using namespace cv;
class Obj2
{
private:
    Vec3b myValue;
    int myCount;
    vector<Vec3b> colors;
    int OriginalPix = 0;

public:
    Obj2()
    {
        Vec3b myValue;
        myCount = 0;
        OriginalPix = 0;
    }
    Obj2(Vec3b value)
    {
        myValue = value;
        myCount = 0;
        OriginalPix = 0;
    }

    ~Obj2()
    {
        // called de-structor
    }
    void addColor(Vec3b color)
    {
        colors.push_back(color);
    }
    vector<Vec3b> getColors()
    {
        return colors;
    }
    Vec3b getValue()
    {
        return myValue;
    }
    void setValue(Vec3b value)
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
    int distance(Vec3b v)
    {
        int dr = myValue[0] - v[0];
        int dg = myValue[1] - v[1];
        int db = myValue[2] - v[2];
        return db * db + dg * dg + dr * dr; // dv^2 = dv^2 + dv^2
    }
    void setOriginalPixCount(int v)
    {
        OriginalPix = v;
    }
    int getOriginalPixCount()
    {
        return OriginalPix;
    }
};
  tuple<Mat, vector<Vec3b>> maincolor(Mat img, int k, vector<Vec3b> Color)
 //int main()
{
    //String fname = "SetImage.jpg";
    //Mat img = imread("C:/Users/vishn/OneDrive - Fairfax County Public Schools/CV/" + fname, IMREAD_UNCHANGED);
    vector<Obj2> array = {};
    Mat imgCopy = img.clone();
    for(int i = 0; i < Color.size(); i++){
        array.push_back(Obj2(Color[i]));
    }
    for (int p = 0; p < k; p++)
    {
        for (int i = 0; i < img.rows; i++)
        {
            for (int j = 0; j < img.cols; j++)
            {
                Vec3b pixel = img.at<Vec3b>(i, j);
                vector<int> distances = {};
                for(int i = 0; i < array.size(); i++){
                    distances.push_back(array[i].distance(pixel));
                }
                int min = *min_element(distances.begin(), distances.end());
                auto it = find(distances.begin(), distances.end(), min);
                int index = distance(distances.begin(), it);
                array[index].addColor(pixel);
                imgCopy.at<Vec3b>(i,j) = array[index].getValue();
                array[index].setCount(array[index].getCount() + 1);
            }
        }
        for(int x = 0; x < array.size(); x++){
            int tempcolors[3];
            for (Vec3b j : array[x].getColors())
            {
                tempcolors[0] += j[0];
                tempcolors[1] += j[1];
                tempcolors[2] += j[2];
            }
            array[x] = Obj2(Vec3b(tempcolors[0] / array[x].getCount(), tempcolors[1] / array[x].getCount(), tempcolors[2] / array[x].getCount()));
            tempcolors[0] = tempcolors[1] = tempcolors[2] = 0;
        }
    }
    vector<Vec3b> newCol = {};
    for(int x = 0; x < array.size(); x++){
        cout << array[x].getValue() << endl;
        newCol.push_back(array[x].getValue());
    }
    return make_tuple(imgCopy, newCol);
}
void main(){
    String fname = "SetImage.jpg";
    Mat img = imread("C:/Users/vishn/OneDrive - Fairfax County Public Schools/CV/" + fname, IMREAD_UNCHANGED);
    resize(img, img, Size(), 0.3, 0.3);
    Scalar lowerBound(48, 91, 128); // Lower bound for brown and similar shades
    Scalar upperBound(107, 148, 180);
    Mat mask;
    inRange(img, lowerBound, upperBound, mask);
    img.setTo(Scalar(255, 255, 255), mask);
    tuple<Mat, vector<Vec3b>> newImg = maincolor(img, 3, {Vec3b(7,11,178), Vec3b(89,9,50), Vec3b(79,1,43), Vec3b(255,255,255), Vec3b(84,124,155), Vec3b(0,0,0)});
    imshow("img", get<0>(newImg));
    waitKey(0);
}
