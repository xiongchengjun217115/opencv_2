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
    cv::Point2f src[4] = {
        {20, 120},
        {550, 50},
        {570, 1050},
        {40, 1020}};

    cv::Point2f dst[4] = {
        {0, 0},
        {710, 0},
        {710, 1010},
        {0, 1010}};

    cv::Mat M = cv::getPerspectiveTransform(src, dst);
    cv::Mat M_inv = M.inv();
    std::vector<cv::Vec3f> circles;
    cv::Mat result2;
    cv::warpPerspective(img, result2, M, cv::Size(711, 1011));
    cv::cvtColor(result2, gray, cv::COLOR_BGR2GRAY);
    cv::GaussianBlur(gray, gray, cv::Size(3, 3), 1.2);
    cv::HoughCircles(gray, circles, cv::HOUGH_GRADIENT,
                     1.2, 12, 80, 31, 8, 15);
    cv::Mat result = img.clone();
    for (const cv::Vec3f &circle : circles)
    {
        std::vector<cv::Point2f> p = {
            {circle[0], circle[1]}};
        std::vector<cv::Point2f> original_p;

        cv::perspectiveTransform(p, original_p, M_inv);

        cv::circle(result, original_p[0], 12,
                   cv::Scalar(0, 255, 0), 2);
    }
    cv::Rect right_roi(550, 0, img.cols - 550, img.rows);
    cv::Mat right_img = img(right_roi);
    cv::Mat right_gray;
    cv::cvtColor(right_img, right_gray, cv::COLOR_BGR2GRAY);
    cv::GaussianBlur(right_gray, right_gray, cv::Size(3, 3), 1.2);

    std::vector<cv::Vec3f> right_circles;

    cv::HoughCircles(right_gray, right_circles,
                     cv::HOUGH_GRADIENT,
                     1.2, 12, 80, 31, 8, 15);

    for (const auto &circle : right_circles)
    {
        cv::Point center(
            cvRound(circle[0]) + right_roi.x,
            cvRound(circle[1]) + right_roi.y);

        cv::circle(result, center, cvRound(circle[2]),
                   cv::Scalar(0, 255, 0), 2);
    }
   // cv::namedWindow("Image1", cv::WINDOW_NORMAL);
    cv::namedWindow("Image2", cv::WINDOW_NORMAL);
  //  cv::imshow("Image1", result2);
    cv::imshow("Image2", result);
    cv::waitKey(0);
    return 0;
}