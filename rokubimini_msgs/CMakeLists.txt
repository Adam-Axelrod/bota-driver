cmake_minimum_required(VERSION 2.8.3)
project(rokubimini_msgs)

add_definitions(-std=c++11 -Wall -Werror)

set(PACKAGE_DEPENDENCIES
    message_generation
    sensor_msgs
    std_msgs
)

find_package(catkin REQUIRED
  COMPONENTS
    ${PACKAGE_DEPENDENCIES}
)

add_message_files(
  FILES
    Command.msg
    Reading.msg
)

add_service_files(
  FILES
    GetSensorConfiguration.srv
    SetSensorConfiguration.srv
)

generate_messages(
  DEPENDENCIES
    sensor_msgs
    std_msgs
)

catkin_package(
  CATKIN_DEPENDS
    ${PACKAGE_DEPENDENCIES}
)
