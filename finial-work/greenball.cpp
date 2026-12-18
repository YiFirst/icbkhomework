// 22,47,98,46,185,244/1.jpg
// 0,64,0,179,207,209/2.jpg
// 28,72,123,38,177,211/3jpg
// 29,65,117,43,179,203/4.jpg

// 16,23,66,57,201,217 grey
// 22,47,105,52,132,204 green

#include <iostream>
#include <opencv2/opencv.hpp>
using namespace cv;
using namespace std;

void dehsv (const string& a, vector<int>& hsv){

    if (a == "1.jpg"){
        hsv = {22,47,98,46,185,244};
    }
    else if (a == "1.jpg"){
        hsv = {0,64,0,179,207,209};
    }
    else if (a == "1.jpg"){
        hsv = {28,72,123,38,177,211};
    }
    else if (a == "1.jpg"){
        hsv = {29,65,117,43,179,203};
    }
    else {
        hsv = {16,23,66,57,201,217, //grey
            22,47,105,52,132,204};//green
    }
}

void divde(Mat &a,Mat &b){
    distanceTransform(a,b,DIST_L2,5);
    double mn, mx;
    minMaxLoc(b, &mn, &mx);
}




// void hsvget (const Mat &a, Mat &b){
// 	Mat kernel = getStructuringElement(MORPH_RECT, Size(50, 50));
//     erode(a, b, kernel);

// }


int main(){
    Mat imgHsv,mask,imgDil,zzzz,fhsv;
    string path = "1.jpg";
    Mat img = imread(path);
    cvtColor(img, imgHsv, COLOR_BGR2HSV);;
    vector<int> hsv;
    dehsv(path, hsv);
    if (path=="5.jpg"){
        Mat m1,m2;
        Scalar lower1(hsv[0], hsv[1], hsv[2]);
        Scalar upper1(hsv[3], hsv[4], hsv[5]);
        inRange(imgHsv, lower1, upper1, m1);
        Scalar lower2(hsv[6], hsv[7], hsv[8]);
        Scalar upper2(hsv[9], hsv[10], hsv[11]);
        inRange(imgHsv, lower2, upper2, m2);
        mask = m1|m2;
    }
    else {Scalar lower(hsv[0], hsv[1], hsv[2]);
          Scalar upper(hsv[3], hsv[4], hsv[5]);
          inRange(imgHsv, lower, upper, mask);
    }

    // Mat kernel = getStructuringElement(MORPH_RECT, Size(7, 7));
	// dilate(mask, imgDil, kernel);
	// erode(imgDil, zzzz, kernel);

    hsvget(zzzz,fhsv);
    namedWindow("Mask", WINDOW_NORMAL);
    resizeWindow("Mask", 800, 600);
    imshow("Mask", fhsv);
    namedWindow("Mask1", WINDOW_NORMAL);
    resizeWindow("Mask1", 800, 600);
    imshow("Mask1", mask);
    waitKey(0);
    return 0;

}