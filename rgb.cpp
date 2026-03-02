#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <tuple>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
using namespace cv;

bool vec3bEquals(const Vec3b& v1, const Vec3b& v2) {
    return v1[0] == v2[0] && v1[1] == v2[1] && v1[2] == v2[2];
}
int main(){
    ifstream infile("C:/Users/vishn/OneDrive - Fairfax County Public Schools/CV/xy.txt");
    const int n = 12;
    vector<tuple<int, int>> arr;
    string line;
    while (getline(infile, line)) {
        istringstream iss(line);    
        vector<string> words;
        string word;
        if (!line.empty()) {
            while (iss >> word) {
                words.push_back(word);
            } 
            arr.push_back(make_tuple(stoi(words[0]),stoi(words[1])));
            for (auto& vec : words) {
                vec.clear();
            }
        }
    }
        
    Mat canvas = Mat(480, 640, CV_8UC3);
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 640; j++){
            canvas.at<Vec3b>(i,j) = Vec3b(255, 0 , 0);
        }
    }
    vector<Vec3b> options = {Vec3b(0,255,0), Vec3b(0,0,255), Vec3b(255, 0,0)};
    for(int a = 3; a < 477; a+=3){
        Vec3b temp = options[0];
        for(int i = 0; i < 3; i++){
            for(int j = 0; j < 640; j++){
                canvas.at<Vec3b>(i+a, j) = temp;
            }
        }
        options.erase(options.begin());
        options.push_back(temp);
    }
    for(int i = 477; i < 480; i++){
        for(int j = 0; j < 640; j++){
            Vec3b temp = options[0];
            canvas.at<Vec3b>(i,j) = temp;
        }
    }
    int count = 1;
    for(tuple<int, int> i : arr){
        Point center(get<0>(i), get<1>(i));
        int radius = 40;
        Vec3b teemp = options[0];
        for (int y = 0; y < canvas.rows; ++y) {
            for (int x = 0; x < canvas.cols; ++x) {
                if ((x - center.x)*(x - center.x) + (y - center.y)*(y - center.y) <= radius*radius) {
                    Vec3b temp = canvas.at<Vec3b>(y,x);
                    if (!vec3bEquals(temp, teemp)){
                        canvas.at<Vec3b>(y, x) = Vec3b(200, 176, 165);
                    }
                    
                }
            }
        }
        if(count == 4){
            options.erase(options.begin());
            options.push_back(teemp);
            count = 1;
        }else{
            count++;
        }
        
    }
    imshow("canvas", canvas);
    imwrite("canvas.jpg", canvas);
    waitKey(0);

}