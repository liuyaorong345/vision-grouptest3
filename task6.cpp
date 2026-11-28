#include <opencv2/opencv.hpp>
using namespace cv;

int main() {
    Mat img = imread("images/logo.png");

    Point center(img.cols / 2, img.rows / 2);
    Mat rot = getRotationMatrix2D(center, 45, 1.0);

    double absCos = abs(rot.at<double>(0, 0));
    double absSin = abs(rot.at<double>(0, 1));
    int newWidth = img.cols * absCos + img.rows * absSin;
    int newHeight = img.cols * absSin + img.rows * absCos;

    rot.at<double>(0, 2) += (newWidth - img.cols) / 2.0;
    rot.at<double>(1, 2) += (newHeight - img.rows) / 2.0;

    Mat result;
    warpAffine(img, result, rot, Size(newWidth, newHeight));

    imwrite("images/task6_rotate.png", result);
    return 0;
}

