#! /bin/bash

catkin build rokubimini_sdk --no-deps --verbose --catkin-make-args run_tests --cmake-args -DCMAKE_CXX_FLAGS="--coverage" -DCMAKE_LD_FLAGS="--coverage"
