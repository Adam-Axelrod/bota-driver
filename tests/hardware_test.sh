#!/bin/bash
export ROS_HOSTNAME="localhost"
cd $HOME/catkin_ws && catkin build rokubimini_sdk -j4 -v --no-deps --catkin-make-args run_tests && catkin_test_results

if [ $? -eq 0 ]; then
    echo -e "Hardware test passed."
    exit 0
else
    RED='\033[0;31m'
    echo -e "${RED}Hardware test failed."
    exit 1
fi
