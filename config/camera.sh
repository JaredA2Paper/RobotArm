#!/usr/bin/env bash
DEV=${1:-/dev/video0}
v4l2-ctl -d "$DEV" --set-ctrl=auto_exposure=1             # 1 = manual
v4l2-ctl -d "$DEV" --set-ctrl=exposure_time_absolute=100  # 10 ms; go up in 100s
v4l2-ctl -d "$DEV" --set-ctrl=white_balance_automatic=0
v4l2-ctl -d "$DEV" --set-ctrl=white_balance_temperature=4600