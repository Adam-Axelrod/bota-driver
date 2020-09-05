#!/bin/bash
export ROS_HOSTNAME="localhost"
cd /root/catkin_ws && catkin build rokubimini_sdk -j4 -v --no-deps --catkin-make-args run_tests

export CATKIN_WS=/root/catkin_ws
rokubimini_cosmo_results_file=$CATKIN_WS/build/rokubimini_cosmo/test_results/rokubimini_cosmo/rostest-test_launch_rokubimini_cosmo.xml

if [ -s $rokubimini_cosmo_results_file ]; then
    echo "The test file $rokubimini_cosmo_results_file is not empty. Printing testing issues:"
    cat $rokubimini_cosmo_results_file
    echo "Hardware test failed."
    exit 1
fi
