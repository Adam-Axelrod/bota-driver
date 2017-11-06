cmake_minimum_required(VERSION 2.8.3)
project(rokubimini_ethercat_ros)

find_package(catkin REQUIRED COMPONENTS
  rokubimini_ethercat_driver
  roscpp
  roslib
  any_node
  any_measurements_ros
  any_measurements
  any_msgs
)

add_definitions("--std=c++11")

###################################
## catkin specific configuration ##
###################################

catkin_package(
  INCLUDE_DIRS include
  LIBRARIES ${PROJECT_NAME}
  CATKIN_DEPENDS rokubimini_ethercat_driver roscpp any_node roslib any_measurements_ros any_measurements any_msgs
)

###########
## Build ##
###########

include_directories(include)
include_directories(${catkin_INCLUDE_DIRS}
)


add_library(${PROJECT_NAME} src/rokubimini_ethercat_ros.cpp)
add_dependencies(${PROJECT_NAME}  ${catkin_EXPORTED_TARGETS})
target_link_libraries(${PROJECT_NAME}
   ${catkin_LIBRARIES}
)

add_executable(rokubimini_ethercat_ros_node src/rokubimini_ethercat_ros_node.cpp)
add_dependencies(rokubimini_ethercat_ros_node ${rokubimini_ethercat_ros_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(rokubimini_ethercat_ros_node
   ${PROJECT_NAME}
   ${catkin_LIBRARIES}
)

#############
## Install ##
#############

# Mark executables and/or libraries for installation
install(TARGETS ${PROJECT_NAME} rokubimini_ethercat_ros_node
 ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
 LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
 RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)

# Mark cpp header files for installation
install(DIRECTORY include/${PROJECT_NAME}/
 DESTINATION ${CATKIN_PACKAGE_INCLUDE_DESTINATION}
 FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
 PATTERN ".svn" EXCLUDE
)

install(DIRECTORY
  #param
  launch
  scripts
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}
)

#############
## Testing ##
#############

## Add gtest based cpp test target and link libraries
# catkin_add_gtest(${PROJECT_NAME}-test test/test_tcan_example.cpp)
# if(TARGET ${PROJECT_NAME}-test)
#   target_link_libraries(${PROJECT_NAME}-test ${PROJECT_NAME})
# endif()

## Add folders to be run by python nosetests
# catkin_add_nosetests(test)
