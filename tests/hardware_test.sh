#!/bin/bash
export ROS_HOSTNAME="localhost"
cd /root/catkin_ws && catkin build rokubimini_sdk -j4 -v --no-deps --catkin-make-args run_tests
