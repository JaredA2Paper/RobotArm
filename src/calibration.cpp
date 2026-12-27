#include "calibration.hpp"
#include "board_config.hpp"
#include <opencv2/core/hal/interface.h>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/persistence.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect/aruco_board.hpp>
#include <opencv2/objdetect/aruco_dictionary.hpp>
#include <opencv2/objdetect/charuco_detector.hpp>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <stdexcept>

Calibration calibrateFromImages(const std::vector<std::string> &paths) 
{
    cv::aruco::Dictionary dict = cv::aruco::getPredefinedDictionary(board::kDictionary);
    cv::aruco::CharucoBoard board(
        board::kSquares,
        board::kSquareMm,
        board::kMarkerMm,
        dict
    );
    cv::aruco::CharucoDetector detector(board);

    Calibration c;
    std::vector<cv::Mat> allObj, allImg;
    std::vector<std::string> usedPaths;

    for (const auto& path : paths) {
        const cv::Mat img = cv::imread(path, cv::IMREAD_GRAYSCALE);
        if (img.empty()) {
            std::cerr << "Skipped (unreadable): " << path << '\n';
            continue;
        }

        if (allObj.empty())
            c.imageSize = img.size();
        else if (img.size() != c.imageSize)
            throw std::runtime_error("Inconsistant image size: " + path);

        std::vector<cv::Point2f> corners;
        std::vector<int> ids;
        detector.detectBoard(img, corners, ids);
        if (ids.size() < 8) {
            std::cerr << "Skipped (too few corners: " << ids.size() << "): " << path << '\n';
            continue;
        }

        cv::Mat obj, pts;
        board.matchImagePoints(corners, ids, obj, pts);
        allObj.push_back(obj);
        allImg.push_back(pts);
        usedPaths.push_back(path);
    }

    if (allObj.size() < 10)
        throw std::runtime_error("only " + std::to_string(allObj.size()) + " usable photos, need at least 10");

    std::vector<cv::Mat> rvecs, tvecs;
    cv::Mat perView;
    c.rms = cv::calibrateCamera(allObj, allImg, c.imageSize, c.K, c.dist, rvecs, tvecs, cv::noArray(), cv::noArray(), perView);
    for (int i = 0; i < perView.rows; ++i)
        std::cout << usedPaths[i] << ": " << perView.at<double>(i) << " px\n";

    return c;
}

void saveCalibration(const Calibration &c, const std::string &path) {
    cv::FileStorage fs(path, cv::FileStorage::WRITE);
    if (!fs.isOpened()) throw std::runtime_error("Cannot write " + path);
    fs << "K"           << c.K;
    fs << "dist"        << c.dist;
    fs << "imageSize"   << c.imageSize;
    fs << "rms"         << c.rms;
}

Calibration loadCalibration(const std::string &path) {
    cv::FileStorage fs(path, cv::FileStorage::READ);
    if (!fs.isOpened()) throw std::runtime_error("Cannot read " + path);
    Calibration c;
    fs["K"]         >> c.K;
    fs["dist"]      >> c.dist;
    fs["imageSize"] >> c.imageSize;
    fs["rms"]       >> c.rms;
    return c;
}

Undistorter::Undistorter(const Calibration& c) {
    cv::Mat R = cv::Mat::eye(3, 3, CV_64F);
    cv::initUndistortRectifyMap(c.K, c.dist, R, c.K, c.imageSize, CV_16SC2, map1_, map2_);
}

cv::Mat Undistorter::operator()(const cv::Mat& frame) const 
{
    cv::Mat out;
    cv::remap(frame, out, map1_, map2_, cv::INTER_LINEAR);
    return out;
}