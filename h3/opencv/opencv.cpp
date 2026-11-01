#include <opencv2/opencv.hpp>
using namespace cv;

int main() {
    Mat src = imread("image01.png");  // 读取图片
    if (src.empty()) { printf("图片读取失败\n"); return -1; }

    Mat gray, bin;
    cvtColor(src, gray, COLOR_BGR2GRAY);
    threshold(gray, bin, 127, 255, THRESH_BINARY);
    namedWindow("Gray",   WINDOW_AUTOSIZE);
    namedWindow("Binary", WINDOW_AUTOSIZE);
    moveWindow("Gray",   50, 50);
    moveWindow("Binary", 50 + gray.cols + 30, 50);   // 右

    imshow("Gray", gray);
    imshow("Binary", bin);

    waitKey(0);
    destroyAllWindows();
    return 0;
}