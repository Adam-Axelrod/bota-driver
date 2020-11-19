cmake_minimum_required(VERSION 3.0.2)
project(bota_device_driver)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
option(BUILD_HW_TESTS "Build the hardware tests" OFF)

if(CATKIN_ENABLE_TESTING)
  set(PACKAGE_DEPENDENCIES
    bota_node
    rokubimini
    rokubimini_manager
    rostest
    rosgraph_msgs
    geometry_msgs
  )
else()
  set(PACKAGE_DEPENDENCIES
    bota_node
    rokubimini
    rokubimini_manager
  )
endif()

find_package(catkin REQUIRED COMPONENTS
  ${PACKAGE_DEPENDENCIES}
)

add_definitions(-std=c++14 -Wall -Werror)

if(CMAKE_COMPILER_IS_GNUCXX) 
  if (CMAKE_CXX_COMPILER_VERSION VERSION_GREATER 7.0) 
    add_definitions(-faligned-new)
  endif() 
endif() 

###################################
## catkin specific configuration ##
###################################

catkin_package(
  INCLUDE_DIRS include
  LIBRARIES ${PROJECT_NAME}
  CATKIN_DEPENDS
  ${PACKAGE_DEPENDENCIES}
)

###########
## Build ##
###########

include_directories(include)
include_directories(${catkin_INCLUDE_DIRS}
)


add_library(${PROJECT_NAME} src/BotaDeviceDriver.cpp)
add_dependencies(${PROJECT_NAME}  ${catkin_EXPORTED_TARGETS})
target_link_libraries(${PROJECT_NAME}
   ${catkin_LIBRARIES}
)

add_executable(${PROJECT_NAME}_node src/${PROJECT_NAME}_node.cpp)
add_dependencies(${PROJECT_NAME}_node ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(${PROJECT_NAME}_node
   ${PROJECT_NAME}
   ${catkin_LIBRARIES}
)

#############
## Install ##
#############

# Mark executables and/or libraries for installation
install(TARGETS ${PROJECT_NAME} ${PROJECT_NAME}_node
 ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
 LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
 RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)

# Mark cpp header files for installation
install(DIRECTORY include/${PROJECT_NAME}/
  DESTINATION ${CATKIN_PACKAGE_INCLUDE_DESTINATION}
)

install(DIRECTORY bin config launch
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}
)

install(PROGRAMS bin/rokubimini_launch.sh
  DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)

if(CATKIN_ENABLE_TESTING)
  if(BUILD_HW_TESTS)
    include_directories(include ${catkin_INCLUDE_DIRS})
    add_rostest_gtest(
        test_${PROJECT_NAME}
        test/launch/${PROJECT_NAME}_boot.test
        test/src/main.cpp
        test/src/TestBotaDeviceDriver.cpp
    )
    add_rostest(test/launch/${PROJECT_NAME}_param.test)
    add_rostest(test/launch/${PROJECT_NAME}_hz.test)
  endif()
endif()
if(TARGET test_${PROJECT_NAME})
  target_link_libraries(
    test_${PROJECT_NAME}
    ${PROJECT_NAME}
  )
endif()

find_package(cmake_clang_tools QUIET)
if(cmake_clang_tools_FOUND)
  add_clang_tooling(
    TARGET
    ${PROJECT_NAME}
    test_${PROJECT_NAME}
    SOURCE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/test
    CT_HEADER_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    CF_FIX)
endif(cmake_clang_tools_FOUND)
