#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

int main()
{
    cv::Mat img = cv::imread("./docs/homework.png");
    if (img.empty())
    {
        std::cout << "Failed to load image" << std::endl;
        return -1;
    }
    cv::Mat gray;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);
    std::vector<cv::Vec3f> circles;
    cv::HoughCircles(gray, circles, cv::HOUGH_GRADIENT,
                     1.2, 12, 100, 37, 8, 15);
    cv::Mat result = img.clone();
    for (const cv::Vec3f &circle : circles)
    {
        cv::Point center(cvRound(circle[0]), cvRound(circle[1]));
        int radius = cvRound(circle[2]);
        cv::circle(result, center, radius, cv::Scalar(0, 255, 0), 2,
                   cv::LINE_AA);
    }
    cv::namedWindow("Image", cv::WINDOW_NORMAL);
    cv::imshow("Image", result);
    cv::waitKey(0);
    return 0;
}