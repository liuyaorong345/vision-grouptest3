#include <opencv2/opencv.hpp>
using namespace cv;

int main() {
    Mat img = imread("images/logo.png");

    Mat gray, binary;
    cvtColor(img, gray, COLOR_BGR2GRAY);
    threshold(gray, binary, 200, 255, THRESH_BINARY_INV);

    Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
    dilate(binary, binary, kernel);

    std::vector<std::vector<Point>> contours;
    findContours(binary, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    Mat result = img.clone();
    drawContours(result, contours, -1, Scalar(0, 0, 255), 2);

    imwrite("images/task5_contour.png", result);
    return 0;
}
