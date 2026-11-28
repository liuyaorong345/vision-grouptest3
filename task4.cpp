#include <opencv2/opencv.hpp>
using namespace cv;

int main() {
    Mat img = imread("images/logo.png");
    Mat b, g, r;
    split(img, std::vector<Mat>({b, g, r}));

    imwrite("images/task4_b.png", b);
    imwrite("images/task4_g.png", g);
    imwrite("images/task4_r.png", r);
    return 0;
}

