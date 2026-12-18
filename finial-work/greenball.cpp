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

auto dehsv ( string a, vector<int> color){

    if (a == "1.jpg"){
        vector<int> color = {22,47,98,46,185,244};
    }
    else if (a == "1.jpg"){
        vector<int> color = {0,64,0,179,207,209};
    }
    else if (a == "1.jpg"){
        vector<int> color = {28,72,123,38,177,211};
    }
    else if (a == "1.jpg"){
        vector<int> color = {29,65,117,43,179,203};
    }
    else (a == "1.jpg"){
        vector<int> color = {16,23,66,57,201,217, //grey
            22,47,105,52,132,204};//green
    }
}




auto hsvget (Mat a, Mat b){
	Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));

}


int main(){
    string path = "1.jpg";
    Mat img = imread(path);


}