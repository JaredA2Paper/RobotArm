# Vision-Guided Robot Arm

An overhead camera finds objects on a board, works out where they are in millimetres, and guides a 3D-printed arm to pick and sort them. The vision code is written in C++20 with OpenCV.

**Status:** in progress. Camera capture and lens calibration work. The arm is not built yet.

| Stage | Status |
| --- | --- |
| Live 1080p capture | Done |
| Lens calibration (ChArUco board) | Done, 0.52 px RMS error |
| Pixel positions to board millimetres (ArUco markers) | Next |
| Object detection by colour, with measured position error | Planned |
| YOLO detector, trained in Python and run from C++ | Planned |
| ESP32 firmware and serial control | Planned |
| Inverse kinematics, then pick and sort | Planned, waiting on parts |

## How it will work

```text
camera -> undistort -> detect objects -> pixels to mm -> arm coordinates -> pick and sort
```

## Results so far

Lens calibration at 1920x1080:

| Measure | Value |
| --- | --- |
| RMS reprojection error | 0.52 px |
| Focal length (fx, fy) | 2005.3, 2007.3 px |
| Image centre (cx, cy) | 947.9, 559.7 px |

With the camera about 80 cm above the board, one millimetre covers about 2.5 pixels, so this error is roughly 0.2 mm on the board. Position accuracy will be measured against a ruler in a later stage.

## Hardware

- Logitech Brio 100 webcam, mounted about 80 cm above the board
- Printed ChArUco board: 7x5 squares, `DICT_6X6_250` markers
- Planned: EEZYbotARM MK2 (3D-printed), ESP32, three MG996R servos and one SG90

## Build

Needs Linux, CMake 3.25 or newer, a C++20 compiler and OpenCV 4.7 or newer. On Arch or CachyOS:

```bash
sudo pacman -S cmake gcc opencv qt6-base
```

Then, from the project folder:

```bash
cmake -S . -B build
cmake --build build
```

## Use

Run both programs from the project folder, because they use relative paths.

**Camera viewer**

```bash
./build/RobotArm        # or ./build/RobotArm 1 for another camera
```

Press `s` to save a photo to `captures/calib/`, and `q` or Esc to quit.

**Lens calibration**

1. Print the ChArUco board and fix it to something flat and stiff.
2. Measure the squares and markers, and put the sizes in `src/board_config.hpp`.
3. Take 15 to 20 photos with the viewer. Vary the position, distance and tilt.
4. Run the calibration:

```bash
./build/calibrate
```

It prints the error and saves the result to `config/calib.yaml`. The calibration is specific to one camera and resolution, so replace the included file with your own.

## Project layout

```text
src/main.cpp            camera viewer
src/calibrate.cpp       calibration program
src/calibration.*       calibration, saving, loading and undistortion
src/board_config.hpp    size and marker type of the printed board
config/calib.yaml       calibration result for my camera
```