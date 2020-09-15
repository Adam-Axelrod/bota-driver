#!/bin/bash
export ROS_HOSTNAME="localhost"
cd $HOME/catkin_ws && catkin build rokubimini_sdk -j1 -v --no-deps --catkin-make-args run_tests && catkin_test_results

if [ $? -ne 0 ]; then
    RED='\033[0;31m'
    echo -e "${RED}Hardware test failed."
    exit 1
fi
