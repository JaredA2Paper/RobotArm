#pragma once
#include <opencv2/objdetect.hpp>

namespace board {
inline const cv::Size kSquares{5, 7};
inline constexpr float kSquareMm = 34.0f;
inline constexpr float kMarkerMm = 24.0f; // 5mm margin
inline const auto kDictionary = cv::aruco::DICT_6X6_250;
}