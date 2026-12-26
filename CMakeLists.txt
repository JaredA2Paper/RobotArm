cmake_minimum_required(VERSION 3.25)
project(RobotArm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # writes build/compile_commands.json for clangd

# No version number here: OpenCV treats "4.7" as "4.x only", so it would reject 5.x
find_package(OpenCV REQUIRED)
if(OpenCV_VERSION VERSION_LESS 4.7)
    message(FATAL_ERROR "Need OpenCV 4.7+ for the ArUco/ChArUco detectors, found ${OpenCV_VERSION}")
endif()

add_executable(RobotArm src/main.cpp)
target_link_libraries(RobotArm PRIVATE ${OpenCV_LIBS})
target_compile_options(RobotArm PRIVATE -Wall -Wextra -Wpedantic)

# From step 3 on, move reusable code into a library so the app and tests share it:
# add_library(vision src/calibration.cpp src/homography.cpp)
# target_include_directories(vision PUBLIC src)
# target_link_libraries(vision PUBLIC ${OpenCV_LIBS})
# target_link_libraries(RobotArm PRIVATE vision)