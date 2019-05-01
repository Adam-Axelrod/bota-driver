cmake_minimum_required(VERSION 2.8.3)
project(rokubimini_gazebo_plugin)

find_package(catkin REQUIRED COMPONENTS
  sensor_msgs
  std_msgs
  geometry_msgs
  message_logger
    any_measurements_ros
    robot_utils
    roscpp
    cosmo_ros
)

find_package(gazebo REQUIRED)

catkin_package(
  INCLUDE_DIRS
    include
    ${GAZEBO_INCLUDE_DIRS}
  CATKIN_DEPENDS
    any_measurements_ros
    robot_utils
    cosmo_ros
)

include_directories(
 include
  ${catkin_INCLUDE_DIRS}
  ${GAZEBO_INCLUDE_DIRS}
)

link_directories(
  ${GAZEBO_LIBRARY_DIRS}
)

add_library(rokubimini_gazebo src/RokubiminiGazeboPlugin.cpp)
add_dependencies(rokubimini_gazebo ${catkin_EXPORTED_TARGETS})
target_link_libraries(rokubimini_gazebo ${catkin_LIBRARIES})
list(APPEND CMAKE_CXX_FLAGS "${GAZEBO_CXX_FLAGS}")

install(
  TARGETS rokubimini_gazebo
  ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)


