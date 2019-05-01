cmake_minimum_required(VERSION 2.8.3)
project(rokubimini_description)

find_package(catkin REQUIRED COMPONENTS
  sensor_msgs
  std_msgs
  xacro
  message_logger
  rokubimini_gazebo_plugin
)

catkin_package(
  CATKIN_DEPENDS
  message_logger
  rokubimini_gazebo_plugin
)

include_directories(
 include
  ${catkin_INCLUDE_DIRS}
  ${GAZEBO_INCLUDE_DIRS}
)

link_directories(
  ${GAZEBO_LIBRARY_DIRS}
)



