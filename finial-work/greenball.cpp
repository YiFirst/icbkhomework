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
        hsv = {0,65,99,23,194,255,
                15,42,84,51,116,200};//green
    }
}

void cirfix(Mat &a){           //修复球形
    Point myPoint(0, 0);
    vector<vector<Point>> contours;
	vector<Vec4i> hierarchy;
    findContours(a, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    // Mat vis;
    // cvtColor(a, vis, COLOR_GRAY2BGR); 
    vector<Rect> boundRect(contours.size());
    for(int i=0;i<contours.size();i++){
        boundRect[i]=boundingRect(contours[i]);//boundingRect可以对findContours输出确定长方形
            float ar = (float)boundRect[i].width/(float)boundRect[i].height;
            if (ar >1.7f && ar<2.3f){
                myPoint.x = boundRect[i].x + boundRect[i].width / 2;
                myPoint.y = boundRect[i].y;
                circle(a,myPoint,23,255,FILLED);
                // rectangle(vis,boundRect[i],Scalar(0,255,0));
            }
            // else{
            //     myPoint.x = boundRect[i].x + boundRect[i].width / 2;
            //     myPoint.y = boundRect[i].y + boundRect[i].height / 2;
            // }
        }
}





void divde(Mat &a,Mat &b,int &n){
    Mat d;
    distanceTransform(a,d,DIST_L2,5);
    double mn, mx;
    minMaxLoc(d, &mn, &mx);
    Mat c ;
    dilate(d, c, getStructuringElement(MORPH_ELLIPSE, Size(15, 15)));
    Mat top, high;
    compare(d,c,top,CMP_GE);
    compare(d, 0.5* mx,high,CMP_GE);
    bitwise_and(top,high,top);    

    Mat point;
    dilate(top,point,getStructuringElement(MORPH_ELLIPSE, Size(15,15)));
    bitwise_and(a, point, a);
    
    Mat air;
    n = connectedComponents(point,air);

    air=air+1;
    Mat subg ;
    dilate(a,subg,getStructuringElement(MORPH_ELLIPSE,Size(5,5)));

    Mat unknown;
    subtract(subg,point,unknown);

    air.setTo(0,unknown);

    Mat vis;
    cvtColor(a, vis, COLOR_GRAY2BGR);
    watershed(vis, air);

}




// void p5 (const Mat &a, Mat &b){
// 	Mat kernel = getStructuringElement(MORPH_RECT, Size(7, 7));
//     erode(a, b, kernel);
// }


int main(){
    Mat imgHsv,mask,imgDil,zzzz,fhsv;
    string path = "5.jpg";
    Mat img = imread(path);
    cvtColor(img, imgHsv, COLOR_BGR2HSV);;
    vector<int> hsv;
    dehsv(path, hsv);
    if (path=="5.jpg"){
        Mat m1,m2;
        Scalar lower1(hsv[0], hsv[1], hsv[2]);
        Scalar upper1(hsv[3], hsv[4], hsv[5]);
        inRange(imgHsv, lower1, upper1, m1);

        Mat kernel = getStructuringElement(MORPH_RECT, Size(7, 7));
        dilate(m1, m1, kernel);
        erode(m1, m1, kernel);

        Scalar lower2(hsv[6], hsv[7], hsv[8]);
        Scalar upper2(hsv[9], hsv[10], hsv[11]);
        inRange(imgHsv, lower2, upper2, m2);
        mask = m2-m1;
        Mat k1 = getStructuringElement(MORPH_RECT, Size(5, 5));
        Mat k2 = getStructuringElement(MORPH_RECT, Size(10, 10));
        Mat k3 = getStructuringElement(MORPH_RECT, Size(2, 2));
        erode(mask, mask, k1);
        dilate(mask, mask, k3);

        Mat bh, s, xy;
        int n = connectedComponentsWithStats(mask, bh, s, xy);
        for (int i = 1; i < n; ++i)
        if (s.at<int>(i, CC_STAT_AREA) < 100)
        mask.setTo(0, bh == i);

        dilate(mask, mask, k2);

        cirfix(mask);



    }
    else {Scalar lower(hsv[0], hsv[1], hsv[2]);
          Scalar upper(hsv[3], hsv[4], hsv[5]);
          inRange(imgHsv, lower, upper, mask);
    }

    // Mat kernel = getStructuringElement(MORPH_RECT, Size(7, 7));
	// dilate(mask, imgDil, kernel);
	// erode(imgDil, zzzz, kernel);


    // namedWindow("Mask", WINDOW_NORMAL);
    // resizeWindow("Mask", 800, 600);
    // imshow("Mask", fhsv);
    namedWindow("Mask1", WINDOW_NORMAL);
    resizeWindow("Mask1", 1200, 900);
    imshow("Mask1", mask);
    waitKey(0);
    return 0;

}