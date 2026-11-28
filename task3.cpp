#include <opencv2/opencv.hpp>
using namespace cv;

int main() {
    Mat img = imread("images/logo.png");

    for (int i = 0; i < img.rows; i++) {
        for (int j = 0; j < img.cols; j++) {
            Vec3b p = img.at<Vec3b>(i, j);

            if (p[0] > 240 && p[1] > 240 && p[2] > 240) {
                p[0] = 0;
                p[1] = 0;
                p[2] = 0;
                img.at<Vec3b>(i, j) = p;
            }
        }
    }

    imwrite("images/task3_black_bg.png", img);
    return 0;
}
