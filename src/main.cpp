#include <exception>
#include <opencv2/opencv.hpp>
#include <filesystem>
#include <format>
#include <iostream>
#include "calibration.hpp"

int main(int argc, char** argv)
{
    int camIndex = 0;
    if (argc > 1) {
        try {
            camIndex = std::stoi(argv[1]);
        } catch (const std::exception&) {
            std::cerr << "Error: invalid camera index\n";
            return 1;
        }
    }

    // CAP_V4L2 forces the Linux backend instead of letting OpenCV guess (GStreamer etc.).
    cv::VideoCapture cap(camIndex, cv::CAP_V4L2);

    if (!cap.isOpened()) {
        std::cerr << "Error: could not open video capture\n";
        return 1;
    }

    cap.set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'));
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 1920);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 1080);

    double w = cap.get(cv::CAP_PROP_FRAME_WIDTH);
    double h = cap.get(cv::CAP_PROP_FRAME_HEIGHT);
    std::cout << "Actual: " << w << "x" << h << '\n';
    if (w != 1920 || h != 1080)
        std::cerr << "Warning: wanted 1920x1080\n";
    if (static_cast<int>(cap.get(cv::CAP_PROP_FOURCC)) != cv::VideoWriter::fourcc('M', 'J', 'P', 'G'))
        std::cerr << "Warning: camera is not using MJPG\n";

    const std::filesystem::path outdir = "captures/calib";
    std::filesystem::create_directories(outdir);
    int snapCount = 0;

    // Preview window, same size as the camera image
    cv::namedWindow("camera", cv::WINDOW_NORMAL | cv::WINDOW_KEEPRATIO);
    cv::resizeWindow("camera", static_cast<int>(w), static_cast<int>(h));

    const Calibration calib = loadCalibration("config/calib.yaml");
    if (calib.imageSize != cv::Size(static_cast<int>(w), static_cast<int>(h))) {
        std::cerr << "Error: calibration is for a different resolution\n";
        return 1;
    }
    const Undistorter undistort(calib);

    cv::Mat frame;
    while (true) {
        cap.read(frame);
        if (frame.empty()) { std::cerr << "Error: empty frame\n"; return 1; }

        const cv::Mat view = undistort(frame);
        cv::imshow("camera", frame);

        const int key = cv::waitKey(1);  // also pumps the GUI event loop: imshow needs it
        if (key == 'q' || key == 27) {
            break;
        } else if (key == 's') {
            std::filesystem::path path;
            do {
                path = outdir / std::format("snap_{:03}.png", snapCount++);
            } while (std::filesystem::exists(path));

            if (cv::imwrite(path.string(), frame))
                std::cout << "Saved: " << path << '\n';
            else
                std::cerr << "Error: could not save " << path << '\n';
        }
    }

    return 0;
}