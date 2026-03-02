#include <opencv2/opencv.hpp>
#include <windows.h>
#include <wininet.h>
#include <iostream>
#include <cmath>
#include <math.h>
#include <iomanip>

#pragma comment(lib, "wininet.lib")
using namespace std;
using namespace cv;
class ImgProperties
{
private:
    Mat image;
    String Color;
    int ShapeCount;
    String ShapeType;
    String Shading;

public:
    ImgProperties(Mat img, int cnt, String color, String shape, String shading)
    {
       image = img;
       Color = color;
       ShapeCount = cnt;
       ShapeType = shape;
       Shading = shading;
    }

    Mat getImg()
    {
        return image;
    }
    int getCount()
    {
        return ShapeCount;
    }
    String getColor()
    {
        return Color;
    }
    String getShape(){
        return ShapeType;
    }
    String getShading(){
        return Shading;
    }
    bool operator==(ImgProperties& other) const {
        return ShapeCount == other.getCount() && Color == other.getColor() && Shading == other.getShading();
    }
    bool operator!=(ImgProperties& other) const {
        return !(ShapeCount == other.getCount() && Color == other.getColor() && Shading == other.getShading());
    }
};
vector<Mat> getImages(int size)
{
    vector<Mat> array(size);
    const char *base_url = "https://www.setgame.com/sites/all/modules/setgame_set/assets/images/new/";
    const char *extension = ".png";
    for (int i = 1; i <= size; i++)
    {
        string url = base_url + to_string(i) + extension;
        HINTERNET hInternet = InternetOpenA("ImageDownloader", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
        HINTERNET hConnect = InternetOpenUrlA(hInternet, url.c_str(), NULL, 0, INTERNET_FLAG_RELOAD, 0);
        vector<uchar> image_data;
        char buffer[1024];
        DWORD bytesRead;
        while (InternetReadFile(hConnect, buffer, sizeof(buffer), &bytesRead) && bytesRead > 0)
        {
            image_data.insert(image_data.end(), buffer, buffer + bytesRead);
        }
        InternetCloseHandle(hConnect);
        InternetCloseHandle(hInternet);
        array[i - 1] = imdecode(image_data, IMREAD_COLOR);
    }
    return array;
}

vector<ImgProperties> getProperties()
{
    vector<Mat> allImages = getImages(81);
    vector<ImgProperties> properties;
    for(Mat image : allImages){
        Mat white_mask, non_white_mask;
        inRange(image, Scalar(255, 255, 255), Scalar(255, 255, 255), white_mask); // make all white black and the object white
        bitwise_not(white_mask, non_white_mask); //inverse black and white
        //imshow("img", white_mask)  ;
        vector<vector<Point>> contours, contours_ex;
        findContours(non_white_mask, contours, RETR_TREE, CHAIN_APPROX_SIMPLE); //all countours inside out from RETR_TREE
        findContours(non_white_mask, contours_ex, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
        vector<double> circularities; 
        for (size_t i = 0; i < contours.size(); i++) {
            double temp = (4 * 3.141592 * contourArea(contours[i]))/(arcLength(contours[i], true) * arcLength(contours[i], true));
            circularities.push_back(temp);
        }
        Mat hsv, mask_red, mask_purple, mask_green;
        cvtColor(image, hsv, COLOR_BGR2HSV);
        //imshow("hsv", hsv);
        Scalar lower_red1 = Scalar(0, 100, 100), upper_red1 = Scalar(10, 255, 255);
        Scalar lower_red2 = Scalar(160, 100, 100), upper_red2 = Scalar(180, 255, 255);
        Scalar lower_purple = Scalar(125, 50, 50), upper_purple = Scalar(155, 255, 255);
        Scalar lower_green = Scalar(35, 100, 100), upper_green = Scalar(85, 255, 255);
        inRange(hsv, lower_red1, upper_red1, mask_red);
        //imshow("hsv", mask_red);
        inRange(hsv, lower_red2, upper_red2, mask_red);
        inRange(hsv, lower_purple, upper_purple, mask_purple);
        inRange(hsv, lower_green, upper_green, mask_green);
        //imshow("red", mask_red);
        //imshow("purple", mask_purple);
        //imshow("green", mask_green);

        // for i in range(all elements):
        // display all element propertie s'
        int red_pixels = countNonZero(mask_red), purple_pixels = countNonZero(mask_purple), green_pixels = countNonZero(mask_green);
        string dominant_color = (red_pixels > purple_pixels && red_pixels > green_pixels) ? "Red" : ((purple_pixels > red_pixels && purple_pixels > green_pixels) ? "Purple" : ((green_pixels > red_pixels && green_pixels > purple_pixels) ? "Green" : "Unknown"));
        double value1 = 0.58; //Squiggle circularity ~ 0.57 to 0.60
        double value2 = 0.535; //Diamond circularity ~ 0.53 to 0.54
        double value3 = 0.775; //Oval circularity ~ 0.77 to 0.78
        double minElement = *std::min_element(circularities.begin(), circularities.end());
        double closest = (abs(minElement - value1) < min(abs(minElement - value2), abs(minElement - value3))) ? value1 : ((std::abs(minElement - value2) < std::abs(minElement - value3)) ? value2 : value3);
        string result = (closest == value1) ? "Squiggle" : (closest == value2) ? "Diamond" : "Oval";
        string shading = (contours_ex.size() == contours.size()) ? "Solid" : (contours_ex.size() * 2 == contours.size()) ? "Outline" : "Striped";
        properties.push_back(ImgProperties(image, contours_ex.size(), dominant_color, result, shading));
    }
    
    return properties;
}

int main(){
    auto start = std::chrono::high_resolution_clock::now();
    vector<ImgProperties> allimages = getProperties();
    vector<ImgProperties> temp;
    vector<Mat> images;
    Mat CombinedImg;
    RNG rng(1640304) ;
    for(int i=0; i<12; i++){
        int index = rng.next() % 81;
        images.push_back(allimages[index].getImg());
        temp.push_back(allimages[index]);
    } 
       
    Mat grid;
    for (int i = 0; i < 3; ++i) {
        Mat row;
        for (int j = 0; j < 4; ++j) {
            if (j == 0)
                row = images[i * 4 + j];
            else
                hconcat(row, images[i * 4 + j], row);
        }
        if (i == 0)
            grid = row;
        else
            vconcat(grid, row, grid);
    }
    Mat output;
    for(ImgProperties img1 : temp){
        for(ImgProperties img2 : temp){
            for(ImgProperties img3 : temp){
                if(img1 != img2 && img1 != img3 && img2 != img3){
                    String colorSame = (img1.getColor() != img2.getColor()) && (img1.getColor() != img3.getColor()) && (img2.getColor() != img3.getColor()) ? "0" : (img1.getColor() == img2.getColor()) && (img1.getColor() == img3.getColor()) && (img2.getColor() == img3.getColor()) ? "1" : "";
                    String shapeSame = (img1.getShape() != img2.getShape()) && (img1.getShape() != img3.getShape()) && (img2.getShape() != img3.getShape()) ? "0" : (img1.getShape() == img2.getShape()) && (img1.getShape() == img3.getShape()) && (img2.getShape() == img3.getShape()) ? "1" : "";
                    String countSame = (img1.getCount() != img2.getCount()) && (img1.getCount() != img3.getCount()) && (img2.getCount() != img3.getCount()) ? "0" : (img1.getCount() == img2.getCount()) && (img1.getCount() == img3.getCount()) && (img2.getCount() == img3.getCount()) ? "1" : "";
                    String shadingSame = (img1.getShading() != img2.getShading()) && (img1.getShading() != img3.getShading()) && (img2.getShading() != img3.getShading()) ? "0" : (img1.getShading() == img2.getShading()) && (img1.getShading() == img3.getShading()) && (img2.getShading() == img3.getShading()) ? "1" : "";
                    String result = colorSame + shapeSame + countSame + shadingSame;
                    if((result.length() == 4) && (count(result.begin(), result.end(), '0') == 3 || count(result.begin(), result.end(), '1') == 3 || count(result.begin(), result.end(), '0') == 4 )){
                        hconcat(img1.getImg(), img2.getImg(), output);
                        hconcat(output, img3.getImg(), output);
                    }
                }
            }
        }
    }
    imshow("Set Found: ", output);
    imshow("Concatenated Image", grid);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    std::cout << "Program execution time: " << duration.count() << " seconds" << std::endl;
    waitKey(0);
    allimages.clear();
    temp.clear();
    images.clear();
    return 0;
}
