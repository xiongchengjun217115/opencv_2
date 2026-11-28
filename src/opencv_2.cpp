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
    cv::GaussianBlur(gray, gray, cv::Size(3, 3), 1.2);
    cv::Point2f src[4] = {
        {20, 120},
        {550, 50},
        {570, 1050},
        {40, 1020}};

    cv::Point2f dst[4] = {
        {0, 0},
        {630, 0},
        {630, 1010},
        {0, 1010}};

    cv::Mat M = cv::getPerspectiveTransform(src, dst);
    cv::cvtColor(M, gray, cv::COLOR_BGR2GRAY);
    cv::Mat M_inv = M.inv();
    std::vector<cv::Vec3f> circles;
    cv::Mat result2;
    cv::warpPerspective(img, result2, M, cv::Size(631, 1011));

    cv::HoughCircles(gray, circles, cv::HOUGH_GRADIENT,
                     1.2, 12, 80, 31, 8, 15);
    cv::Mat result = img.clone();
    for (const cv::Vec3f &circle : circles)
    {
        cv::Point center(cvRound(circle[0]), cvRound(circle[1]));
        int radius = cvRound(circle[2]);
        cv::circle(result, center, radius, cv::Scalar(0, 255, 0), 2,
                   cv::LINE_AA);
    }
    cv::namedWindow("Image1", cv::WINDOW_NORMAL);
    cv::namedWindow("Image2", cv::WINDOW_NORMAL);
    cv::imshow("Image1", result2);
    cv::imshow("Image2", result);
    cv::waitKey(0);
    return 0;
}