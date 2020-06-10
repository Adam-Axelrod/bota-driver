#!/bin/bash

# This directory can have its own .clang-tidy config file but if not, MoveIt's will be provided
if [ ! -f .clang-tidy ]; then
    wget "https://raw.githubusercontent.com/ros-planning/moveit/melodic-devel/.clang-tidy"
fi

export CATKIN_WS=/root/catkin_ws
# Run clang-tidy
echo "Running clang-tidy check"
for file in $(find $CATKIN_WS/build -name compile_commands.json) ; do
        run-clang-tidy -fix -p $(dirname $file)
done

cd $CATKIN_WS/src/rb_log_sim

echo "Showing changes in code:"
git --no-pager diff

# Make sure no changes have occured in repo
if ! git diff-index --quiet HEAD --; then
    # changes
    echo "clang-tidy test failed: changes required to comply linting rules. See diff above.";
    exit 1 # error
fi

echo "Passed clang-tidy test"