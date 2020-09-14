FROM osrf/ros:melodic-ros-base

WORKDIR /root/catkin_ws

SHELL ["/bin/bash", "-c"]


RUN mkdir /root/catkin_ws/src \
    && apt-get update \
    && apt-get install -y \
    apt-utils \
    wget \
    ssh \
    python-catkin-tools \
    python3-vcstool

COPY . /root/catkin_ws/src/rokubimini_sdk

RUN echo "source /opt/ros/melodic/setup.bash" >> ~/.bashrc \
    && echo "source ~/catkin_ws/devel/setup.bash" >> ~/.bashrc

RUN cd /root/catkin_ws/src \
    && vcs import < rokubimini_sdk.rosinstall \
    && source /opt/ros/melodic/setup.bash \
    && cd /root/catkin_ws/ \
    && rosdep update \
    && rosdep install --from-path src --ignore-src -y -r --skip-keys="cmake_clang_tools cmake_code_coverage" \
    && apt-get clean \
    && catkin build rokubimini_sdk
