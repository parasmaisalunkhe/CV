//
#include <fstream>
#include <iostream>
//
using namespace std;
//
typedef unsigned char uchar;
//
//
//
int main(int argc, char *argv[])
{
    ofstream fout;
    //
    int column = 0;
    uchar img[480][640][3];

    for (int r = 0; r < 480; r++)
    {
        for (int c = 0; c < 640; c++)
        {
            if (!(r <= 240 && r >= 220) && !(c <= 330 && c >= 310)){
                img[r][c][1] = 255;
            }else{
                img[r][c][0] = 255;
                img[r][c][1] = 0;
                img[r][c][2] = 0;
            }
        }
    }

    int count = 0;
    int x = 10;
    for (int r = 10; r <= 480; r += 10)
    {
        for (int c = x; c < 640; c += 20)
        {
            for (int i = 0; i < 10; i++)
            {
                for (int j = 0; j < 10; j++)
                {
                    if (r != 240 && r != 230 && c != 330 && c != 320)
                    {
                        img[r - j][c - i][0] = 255;
                        img[r - j][c - i][2] = 255;
                    }
                    else
                    {
                        img[r - j][c - i][0] = 255;
                        img[r - j][c - i][1] = 0;
                        img[r - j][c - i][2] = 0;
                    }
                }
            }
        }
        if (count % 2 == 0)
        {
            x = 0;
        }
        else
        {
            x = 10;
        }
        count++;
    }
    //
    //
    fout.open("red_green.ppm");
    //
    fout << "P6" << endl;
    //
    fout << "640 480" << endl
         << "255" << endl;
    //
    for (int r = 0; r < 480; r++)
    {
        for (int c = 0; c < 640; c++)
        {
            fout << img[r][c][0] << img[r][c][1] << img[r][c][2] << flush;
            //
            //               NOT endl !!!
        }
    }
    //
    fout.close();
    //
    return 0;
}
//
// end of file
//
