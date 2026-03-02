//
// 27 Sept 2023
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
//
//
class Obj
{
   private :
      //
      int myValue ;
      int myCount ;
      //
   public :
      //
      Obj()
      {
         myValue = 0 ;
         myCount = 0 ;
      }
      //
      Obj( int value )
      {
         myValue = value ;
         myCount = 0 ;
      }
      //
      ~Obj()
      {
         // called de-structor
      }
      //
      int getValue()
      {
         return myValue ;
      }
      //
      int getCount()
      {
         return myCount ;
      }
      //
      void setValue( int v )
      {
         myValue = v ;
      }
      //
      void setCount( int c )
      {
         myCount = c ;
      }
      //
      int distance( int v )
      {
         int dv = myValue - v ;
         //
         return dv*dv ;
      }
} ;
//
//
//
int main( int argc , char* argv[] )
{
   Mat img ;
   //
   img = imread( "yoda.png" , IMREAD_UNCHANGED ) ;
   //
   cout << img . channels() << endl ;
   //
   //
   //
   Obj black ;
   //
   Obj white( 255 ) ;
   //
   //
   //
   for( int r = 0 ; r < img . rows ; r++ )
   {
      for( int c = 0 ; c < img . cols ; c++ )
      {
         int pixel = img . at<uchar> ( r , c ) ;
         //
         int d000 = black . distance( pixel ) ;
         int d255 = white . distance( pixel ) ;
         //
         if( d000 < d255 )
         {
            img . at<uchar> ( r , c ) = 0 ;
            //
            black . setCount( black . getCount() + 1 ) ;
         }
         else
         {
            img . at<uchar> ( r , c ) = 255 ;
            //
            white . setCount( white . getCount() + 1 ) ;
         }
      }
   }
   //
   int m = black . getCount() + white . getCount() ;
   //
   cout << ( black . getCount() * 1.0 / m )  << endl ;
   //
   cout << ( white . getCount() * 1.0 / m )  << endl ;
   //
   //
   //
   imshow( "Yoda" , img ) ;
   //
   waitKey() ;
   //
   return 0 ;
}
//
// end
//