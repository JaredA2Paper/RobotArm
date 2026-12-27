#pragma once
#include <opencv2/core.hpp>
#include <string>
#include <vector>

struct Calibration {
    cv::Mat K, dist;        // camera matrix, distortion
    cv::Size imageSize;
    double rms = 0.0;       // average error in pixels
};

Calibration calibrateFromImages(const std::vector<std::string>& paths);
void saveCalibration(const Calibration& c, const std::string& path);
Calibration loadCalibration(const std::string& path);

class Undistorter {
public:
    explicit Undistorter(const Calibration& c);
    cv::Mat operator()(const cv::Mat& frame) const;
private:
    cv::Mat map1_, map2_;
};