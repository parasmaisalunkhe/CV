//
#include <fstream>
#include <iostream>
//
using namespace std ;
//
typedef unsigned char uchar ;
//
//
//
int main( int argc , char* argv[] )
{
    ofstream fout          ;
    //
    int column = 0;
    uchar img[512][512];

      for (int r = 0; r < 512; r++) {
        for (int c = 0; c < 256; c++) {
            for(int i = 0; i < 2; i++){
                img[r][column] = (uchar)c;
                column++;
            }
        }
        column = 0;
    }
    for(int r = 0; r < 65; r++){
        for(int c = 0; c < 65; c++){
            img[64+r][64+c] = (uchar)127;
            img[64+r][384+c] = (uchar)127;
        }
    }
    //
    //
    //
    fout . open( "demo.pgm" ) ;
    //
    fout << "P5" << endl ;
    //
    fout << "512 512" << endl << "255" << endl ;
    //
    for( int r = 0 ; r < 512 ; r++ )
    {
        for(int  c = 0 ; c < 512 ; c++ )
        {
            fout << img[r][c] << flush ;
            //
            //               NOT endl !!!
        }
    }
    //
    fout . close() ;
    //
    return 0 ;
}
//
// end of file
//
