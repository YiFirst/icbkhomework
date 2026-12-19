#include <iostream>
#include <opencv2/opencv.hpp>
using namespace cv;
using namespace std;

void dehsv (const string& a, vector<int>& hsv,vector<int>& q,vector<double>& e){

    if (a == "1.jpg"){
        hsv = {22, 47, 98, 46, 185, 244};
    q = {22, 38, 20000, 130000,3};
    e = {0.5, 2.0, 0.35};
    }
    else if (a == "2.jpg"){
        hsv = hsv = {27, 60, 140, 33, 150, 200};
    q = {1, 2, 549, 4000,9};
    e = {0.6, 1.35, 0.5};
    }
    else if (a == "3.jpg"){
        hsv = {26,70,110, 38,200,235,
       24,80,120, 40,200,230};
    q = {1, 2, 549, 2600,7};
    e = {0.75, 1.35, 0.50};
    }
    else if (a == "4.jpg"){
        hsv = {26,70,110, 38,200,235,
           24,80,120, 40,200,230};
    q = {11, 20, 5626, 22505,3};
    e = {0.75, 1.35, 0.55};

    }
    // else {
    //     {25, 25, 90, 70, 200, 255,
    //    21, 85, 90, 25, 160, 160};;//green
    // }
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
            if (ar >1.15f && ar<2.3f){
                myPoint.x = boundRect[i].x + boundRect[i].width / 2 - 7;
                myPoint.y = boundRect[i].y + boundRect[i].height / 2 +5;
                circle(a,myPoint,23,255,FILLED);
                // rectangle(vis,boundRect[i],Scalar(0,255,0));
            }
            // else{
            //     myPoint.x = boundRect[i].x + boundRect[i].width / 2;
            //     myPoint.y = boundRect[i].y + boundRect[i].height / 2;
            //     circle(a,myPoint,23,255,FILLED);
            // }
        }
}

void fkmask(Mat &a,vector<int>& q,vector<double>& e){
    morphologyEx(a, a, MORPH_OPEN,
            getStructuringElement(MORPH_ELLIPSE, Size(q[0], q[0])));
        morphologyEx(a, a, MORPH_CLOSE,
            getStructuringElement(MORPH_ELLIPSE, Size(q[1], q[1])));

        Mat labels, stats, centroids;
        int n = connectedComponentsWithStats(a, labels, stats, centroids);
        Mat fk = Mat::zeros(a.size(), CV_8UC1);
        for (int i = 1; i < n; i++) {
            int w = stats.at<int>(i, CC_STAT_WIDTH);
            int h = stats.at<int>(i, CC_STAT_HEIGHT);
            int area = stats.at<int>(i, CC_STAT_AREA);
            float ar = (float)w / h;
            float fill = (float)area / (w * h);


            if (area > q[2] && area < q[3] &&
                ar > e[0] && ar < e[1] && fill > e[2])
                fk.setTo(255, labels == i);
        }
        morphologyEx(fk, fk, MORPH_CLOSE,
            getStructuringElement(MORPH_ELLIPSE, Size(q[4], q[4])));
    // namedWindow("Mask", WINDOW_NORMAL);
    // resizeWindow("Mask", 800, 600);
    // imshow("Mask", a);
        a = fk;
}

void divde(Mat &a,Mat &b,string f){
    Mat d;
    distanceTransform(a,d,DIST_L2,5);
    double mn, mx;
    minMaxLoc(d, &mn, &mx);
    Mat c ;
    dilate(d, c, getStructuringElement(MORPH_ELLIPSE, Size(10, 10)));
    Mat top, high;
    compare(d,c,top,CMP_GE);

    double fk;

    if (f == "1.jpg"){
        fk=0.5;
    }else if (f == "2.jpg"){
        fk=0.5;
    }else if (f == "3.jpg"){
        fk=0.5;
    }else if (f == "4.jpg"){
        fk=0.7;
    }else if (f == "5.jpg"){
        fk=0.7;
    }
    compare(d, fk* mx,high,CMP_GE);
    bitwise_and(top,high,top);  
    
    // namedWindow("Mask", WINDOW_NORMAL);
    // resizeWindow("Mask", 800, 600);
    // imshow("Mask", a);

    Mat point;
    dilate(top,point,getStructuringElement(MORPH_ELLIPSE, Size(5,5)));
    bitwise_and(a, point, point);
    
    Mat air;
    int n = connectedComponents(point,air);

    air=air+1;
    Mat subg ;
    dilate(a,subg,getStructuringElement(MORPH_ELLIPSE,Size(5,5)));

    Mat unknown;
    subtract(subg,point,unknown);

    air.setTo(0,unknown);

    Mat vis;
    cvtColor(a, vis, COLOR_GRAY2BGR);
    watershed(vis, air);

    a.setTo(Scalar(0), (air == -1));

	erode(a, a, getStructuringElement(MORPH_RECT, Size(4,4)));//开缝

    double bi = sqrt((double)b.rows * b.cols / (2730.0 * 1536.0));

    vector<vector<Point>> contours;
	vector<Vec4i> hierarchy;
    findContours(a, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    drawContours(b,contours,-1,Scalar(254,107,77),8*bi);

        double mnv, mxv;
        minMaxLoc(air, &mnv, &mxv);      
        int idx = 1;
        for (int k = 2; k <= (int)mxv; k++) {      
        Mat m = (air == k);                
        vector<vector<Point>> cs;
        findContours(m, cs, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
        if (cs.empty()) continue;
        int mi = 0; double best = 0;
        for (int i = 0; i < (int)cs.size(); i++) {
            double a = contourArea(cs[i]);
            if (a > best) { best = a; mi = i; }
        }

        Rect r = boundingRect(cs[mi]);        
        // rectangle(b, r, Scalar(0, 255, 0), 6*bi); 
        putText(b, to_string(idx++), Point(r.x, r.y - 4),
                FONT_HERSHEY_SIMPLEX, 2*bi, Scalar(255, 0, 0), 6*bi);
    }

}

void degray(Mat &a){
    Mat bh, s, xy;
        morphologyEx(a, a, MORPH_OPEN,
         getStructuringElement(MORPH_ELLIPSE, Size(11,11)));
        int v = connectedComponentsWithStats(a, bh, s, xy);

        for (int i = 1; i < v; ++i)
        if (s.at<int>(i, CC_STAT_AREA) < 802 || s.at<int>(i, CC_STAT_AREA) > 1349)
        a.setTo(0, bh == i);
        
    Point myPoint(0, 0);
    vector<vector<Point>> contours;
	vector<Vec4i> hierarchy;
    findContours(a, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    // Mat vis;
    // cvtColor(a, vis, COLOR_GRAY2BGR); 
    vector<Rect> boundRect(contours.size());
    for (int w = 0; w < (int)contours.size(); w++) {
    boundRect[w] = boundingRect(contours[w]);

    float ar = (float)boundRect[w].width / boundRect[w].height;
    float ext = contourArea(contours[w]) /
                (float)(boundRect[w].width * boundRect[w].height);

    if (ar < 0.8f || ar > 1.4f ||
        boundRect[w].width < 28 || boundRect[w].width > 52 ||
        boundRect[w].height < 28 || boundRect[w].height > 52 ||
        ext < 0.60f) {
        drawContours(a, contours, w, Scalar(0), FILLED);
    }
}
}


// void p5 (const Mat &a, Mat &b){
// 	Mat kernel = getStructuringElement(MORPH_RECT, Size(7, 7));
//     erode(a, b, kernel);
// }


int main(){
    Mat bh, s, xy;
    Mat imgHsv,mask,imgDil,zzzz,fhsv;

    for(int u =0;u < 5;u++){
    vector<string>pa = {"1.jpg","2.jpg","3.jpg","4.jpg","5.jpg"};
    string path = pa[u];
    Mat img = imread(path);
    cvtColor(img, imgHsv, COLOR_BGR2HSV);
    vector<int> hsv,q;vector<double> e;
    dehsv(path, hsv,q,e);
    if (path=="5.jpg"){
        Mat m1,m2, gray;
        inRange(imgHsv, Scalar(25, 25, 90),  Scalar(70, 200, 255), m1);
        inRange(imgHsv, Scalar(21, 85, 90),  Scalar(25, 160, 160), m2);
        inRange(imgHsv, Scalar(5, 30, 45),   Scalar(35, 120, 150), gray);

        degray(gray);

        // namedWindow("Mask3", WINDOW_NORMAL);
        // resizeWindow("Mask3", 1200, 900);
        // imshow("Mask3", gray);

        Mat kernel = getStructuringElement(MORPH_RECT, Size(7, 7));
        dilate(m1, m1, kernel);
        erode(m1, m1, kernel);

        // Scalar lower2(hsv[6], hsv[7], hsv[8]);
        // Scalar upper2(hsv[9], hsv[10], hsv[11]);
        // inRange(imgHsv, lower2, upper2, m2);
        mask = m2|m1;
        mask = mask|gray;
        Mat k1 = getStructuringElement(MORPH_RECT, Size(6, 6));
        Mat k2 = getStructuringElement(MORPH_RECT, Size(12, 12));
        Mat k3 = getStructuringElement(MORPH_RECT, Size(2, 2));
        int n = connectedComponentsWithStats(mask, bh, s, xy);

        erode(mask, mask, k1);
        for (int i = 1; i < n; ++i)
        if (s.at<int>(i, CC_STAT_AREA) < 500)
        mask.setTo(0, bh == i);

        dilate(mask, mask, k3);

        
        
        for (int i = 1; i < n; ++i)
        if (s.at<int>(i, CC_STAT_AREA) < 100)
        mask.setTo(0, bh == i);

        dilate(mask, mask, k2);

        cirfix(mask);
    }
    else 
    {
        Mat m1,m2,m3;
        inRange(imgHsv, Scalar(hsv[0],hsv[1],hsv[2]), 
                        Scalar(hsv[3],hsv[4],hsv[5]), m1);
        inRange(imgHsv, Scalar(hsv[6],hsv[7],hsv[8]), 
                        Scalar(hsv[9],hsv[10],hsv[11]), m2);
        inRange(imgHsv, Scalar(18,185,100), Scalar(45,255,255), m3);

        mask = (m1 | m2) & ~m3;
        
        fkmask(mask,q,e);
    }

    divde(mask,img,path);    

    // Mat kernel = getStructuringElement(MORPH_RECT, Size(7, 7));
	// dilate(mask, imgDil, kernel);
	// erode(imgDil, zzzz, kernel);

    // namedWindow("Mask", WINDOW_NORMAL);
    // resizeWindow("Mask", 800, 600);
    // imshow("Mask", fhsv);
    // namedWindow(path, WINDOW_NORMAL);
    // resizeWindow(path, 1200, 900);
    // imshow(path, mask);

    namedWindow(path, WINDOW_NORMAL);
    resizeWindow(path, 1200, 900);
    imshow(path, img);

    waitKey(1);
    }
    cout << "ESC" << endl;
    while(true){
        int key = waitKey(30);   
        if(key == 27) break;    
    }

    destroyAllWindows();
    return 0;
}