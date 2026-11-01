// armor.cpp — HSV 阈值分割 + 轮廓提取，检测装甲板两条灯条并绘制矩形框
// 编译: g++ armor.cpp -o armor `pkg-config --cflags --libs opencv4`
// 运行: ./armor [输入图] [输出图]   默认 armor.png -> result.png
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Bar {
    cv::Rect rect;
    cv::Point2f center;
};

// 判断左右两条灯条能否配成一对装甲板
static bool isMatchedPair(const Bar &l, const Bar &r) {
    const float dh = std::abs(l.rect.height - r.rect.height) /
                     static_cast<float>(std::max(l.rect.height, r.rect.height));
    const float dy = std::abs(l.center.y - r.center.y) /
                     static_cast<float>(std::max(l.rect.height, r.rect.height));
    const float ratio = r.center.x - l.center.x;
    return dh < 0.35f && dy < 0.35f && ratio > 1.2f * std::max(l.rect.width, r.rect.width);
}

int main(int argc, char **argv) {
    const std::string inPath  = (argc > 1) ? argv[1] : "armor.png";
    const std::string outPath = (argc > 2) ? argv[2] : "result.png";

    cv::Mat img = cv::imread(inPath);
    if (img.empty()) {
        std::cerr << "无法读取图片: " << inPath << std::endl;
        return -1;
    }

    // 1) BGR -> HSV，蓝色灯条阈值分割
    cv::Mat hsv, mask;
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);
    cv::inRange(hsv, cv::Scalar(90, 120, 180), cv::Scalar(140, 255, 255), mask);

    // 2) 轮廓提取，按灯条形状特征筛选（面积足够、细长、填充率不过低）
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    std::vector<Bar> bars;
    for (const auto &c : contours) {
        const double area = cv::contourArea(c);
        if (area < 300) continue;
        const cv::Rect r = cv::boundingRect(c);
        if (r.width == 0) continue;
        const float aspect = static_cast<float>(r.height) / r.width;   // 灯条高宽比
        const float fill   = static_cast<float>(area) / (r.width * r.height);
        if (aspect < 1.5f || fill < 0.40f) continue;
        bars.push_back({r, cv::Point2f(r.x + r.width / 2.0f, r.y + r.height / 2.0f)});
    }
    std::sort(bars.begin(), bars.end(),
              [](const Bar &a, const Bar &b) { return a.center.x < b.center.x; });

    std::cout << "检测到候选灯条: " << bars.size() << " 条" << std::endl;
    for (const auto &b : bars) {
        std::cout << "  rect = [" << b.rect.x << ", " << b.rect.y << ", "
                  << b.rect.width << ", " << b.rect.height << "]" << std::endl;
    }

    // 3) 画出每个灯条自身的矩形框（绿色）
    cv::Mat result = img.clone();
    for (const auto &b : bars) {
        cv::rectangle(result, b.rect, cv::Scalar(0, 255, 0), 2);
        cv::circle(result, cv::Point(static_cast<int>(b.center.x),
                                     static_cast<int>(b.center.y)),
                   2, cv::Scalar(0, 255, 0), -1);
    }

    // 4) 最左与最右灯条配成一对，画出整块装甲板的矩形框（红色）
    if (bars.size() >= 2) {
        Bar left = bars.front(), right = bars.back();
        if (isMatchedPair(left, right)) {
            const int x0 = std::min(left.rect.x, right.rect.x);
            const int y0 = std::min(left.rect.y, right.rect.y);
            const int x1 = std::max(left.rect.x + left.rect.width, right.rect.x + right.rect.width);
            const int y1 = std::max(left.rect.y + left.rect.height, right.rect.y + right.rect.height);
            const cv::Rect armorBox(x0, y0, x1 - x0, y1 - y0);
            cv::rectangle(result, armorBox, cv::Scalar(0, 0, 255), 2);
        } else {
            std::cout << "左右灯条配对校验未通过，仅绘制灯条框" << std::endl;
        }
    }

    cv::imwrite(outPath, result);
    std::cout << "结果已保存: " << outPath << std::endl;

    cv::imshow("mask", mask);
    cv::imshow("result", result);
    cv::waitKey(0);
    return 0;
}
