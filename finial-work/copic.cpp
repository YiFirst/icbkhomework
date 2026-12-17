#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
using namespace cv;
using namespace std;


int main()
{
    // VideoCapture cap(0);
    string path = "5.jpg";
    Mat img = imread(path);
    Mat imgHSV, mask, imgColor;
        Mat imgHSV1, mask1, imgColor1, maska;
    int hmin = 0, smin = 0, vmin = 0;
    int hmax = 179, smax = 255, vmax = 255;
    int hmin1 = 0, smin1 = 0, vmin1 = 0;
    int hmax1 = 179, smax1 = 255, vmax1 = 255;

    namedWindow("Trackbars1", (640, 200)); // Create Window
    createTrackbar("Hue Min", "Trackbars1", &hmin, 179);
    createTrackbar("Hue Max", "Trackbars1", &hmax, 179);
    createTrackbar("Sat Min", "Trackbars1", &smin, 255);
    createTrackbar("Sat Max", "Trackbars1", &smax, 255);
    createTrackbar("Val Min", "Trackbars1", &vmin, 255);
    createTrackbar("Val Max", "Trackbars1", &vmax, 255);

    namedWindow("Trackbars2", (640, 200)); // Create Window
    createTrackbar("Hue Min", "Trackbars2", &hmin1, 179);
    createTrackbar("Hue Max", "Trackbars2", &hmax1, 179);
    createTrackbar("Sat Min", "Trackbars2", &smin1, 255);
    createTrackbar("Sat Max", "Trackbars2", &smax1, 255);
    createTrackbar("Val Min", "Trackbars2", &vmin1, 255);
    createTrackbar("Val Max", "Trackbars2", &vmax1, 255);

    while (true) {

        // cap.read(img);

        cvtColor(img, imgHSV, COLOR_BGR2HSV);

        Scalar lower(hmin, smin, vmin);
        Scalar upper(hmax, smax, vmax);
        inRange(imgHSV, lower, upper, mask);



        cvtColor(img, imgHSV1, COLOR_BGR2HSV);

        Scalar lower1(hmin1, smin1, vmin1);
        Scalar upper1(hmax1, smax1, vmax1);
        inRange(imgHSV1, lower1, upper1, mask1);


        // hmin, smin, vmin, hmax, smax, vmax;
        cout << hmin << "," << smin << "," << vmin << "," << hmax << "," << smax << "," << vmax << endl;
        cout << hmin1 << "," << smin1 << "," << vmin1 << "," << hmax1 << "," << smax1 << "," << vmax1 << endl;
        namedWindow("Image", WINDOW_NORMAL);
        resizeWindow("Image", 800, 600);

        namedWindow("Mask", WINDOW_NORMAL);
        resizeWindow("Mask", 800, 600);
        imshow("Image", img);
        imshow("Mask", mask);

        namedWindow("Mask1", WINDOW_NORMAL);
        resizeWindow("Mask1", 800, 600);
        imshow("Mask1", mask1);
        
        bitwise_or(mask, mask1, maska);

        namedWindow("Maska", WINDOW_NORMAL);
        resizeWindow("Maska", 800, 600);
        imshow("Maska", maska);

        if (waitKey(1) == 27) break; 
        waitKey(1);
    }
}