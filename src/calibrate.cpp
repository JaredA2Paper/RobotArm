#include "calibration.hpp"
#include <opencv2/opencv.hpp>
#include <exception>
#include <filesystem>
#include <iostream>

int main()
{
    try {
        std::vector<std::string> paths;
        cv::glob("captures/calib/*.png", paths);
        std::cout << "Found " << paths.size() << " photos\n";

        Calibration const c = calibrateFromImages(paths);
        std::cout << "RMS: " << c.rms << " px\n" 
                  << "Image size: " << c.imageSize << '\n' 
                  << "K:\n" << c.K << '\n';

        if (c.rms > 1.0)
            std::cerr << "Warning: RMS is high, check for blurry photos and the squares size\n";

        std::filesystem::create_directories("config");
        saveCalibration(c , "config/calib.yaml");
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}