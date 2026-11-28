#include <opencv2/opencv.hpp>
using namespace cv;

int main() {
    Mat img = imread("images/logo.png");
    Mat gray;
    cvtColor(img, gray, COLOR_BGR2GRAY);
    imwrite("images/task2_gray.png", gray);
    return 0;
}

