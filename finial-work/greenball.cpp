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

vector<vector<int>> color {{69,105,198,159,255,255},//blue mi:90,85,190,110,255,255;gt:69,105,198,159,255,255
                            {160,91,187,179,255,255},
                            {0,91,187,55,255,255}}; //red mi:0,91,187,179,255,255,gt:0,123,220,52,255,255
    

void contour(Mat img,Mat img2,int a){
    vector<vector<Point>> contours;
	vector<Vec4i> hierarchy;
    vector<vector<int>> colors {{255,0,0},{0,0,255}};
	findContours(img, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
	vector<vector<Point>> conPoly(contours.size());
	vector<Rect> boundRect(contours.size());
    for(int i=0;i<contours.size();i++){
        int area = contourArea(contours[i]);
		cout << area << endl;

        if (area > 5000 && area<5000000){
            boundRect[i]=boundingRect(contours[i]);
            float ar = (float)boundRect[i].width/(float)boundRect[i].height;
            if (ar >0.7&&ar<1.3){
                rectangle(img2,boundRect[i],Scalar(colors[a][0],colors[a][1],colors[a][2]),2);
            }
        }
    }
}

void getcolor(Mat img){
    Mat imgHSV;
    cvtColor(img, imgHSV, COLOR_BGR2HSV);
    for (int i =0;i<color.size()-1;i++)
    {
    Scalar lower(color[i][0], color[i][1], color[i][2]);
    Scalar upper(color[i][3], color[i][4], color[i][5]);
    Mat mask;
    if (i==1){
        Mat r1,r2;
        inRange(imgHSV, lower, upper, r1);
        Scalar lower1(color[i+1][0], color[i+1][1], color[i+1][2]);
        Scalar upper1(color[i+1][3], color[i+1][4], color[i+1][5]);
        inRange(imgHSV, lower1, upper1, r2);
        mask = r1|r2;
        
    }
    else
    {
    inRange(imgHSV, lower, upper, mask);
    }
    imshow (to_string(i),mask);
    contour(mask,img,i);
    imshow("Image", img);
}
}










int main() {
    Mat imgHSV, imgGray, imgBlur, imgDil, imgCanny;

    VideoCapture cap(0);
    Mat img;
    if (!cap.isOpened()) {
        cerr << "摄像头打开失败" << endl;
        return -1;
    }

    // namedWindow("Trackbars", WINDOW_AUTOSIZE);
    // resizeWindow("Trackbars", 640, 200);
    // createTrackbar("Hue Min", "Trackbars", &hmin, 179);
    // createTrackbar("Hue Max", "Trackbars", &hmax, 179);
    // createTrackbar("Sat Min", "Trackbars", &smin, 255);
    // createTrackbar("Sat Max", "Trackbars", &smax, 255);
    // createTrackbar("Val Min", "Trackbars", &vmin, 255);
    // createTrackbar("Val Max", "Trackbars", &vmax, 255);

    while (true) {
        cap.read(img);
        if (img.empty()) break;     
        // cvtColor(img, imgGray, COLOR_BGR2GRAY);
        GaussianBlur(img, imgBlur, Size(3, 3), 3, 0);
        getcolor(imgBlur);
        // Canny(imgBlur, imgCanny, 25, 75);
        // Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
        // dilate(imgCanny, imgDil, kernel);
        // imshow("Image HSV", imgHSV);
        // imshow("Image Gray", imgGray);
        // imshow("Image Canny", imgCanny);
        // imshow("Image Dil", imgDil);

        if (waitKey(30) == 27) break;  
    }

    return 0;
}
