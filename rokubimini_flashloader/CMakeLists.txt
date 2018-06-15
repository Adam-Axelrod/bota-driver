cmake_minimum_required(VERSION 2.8.3)
project(rokubimini_flashloader)

add_definitions(-std=c++11)

find_package(catkin REQUIRED
  COMPONENTS
    soem
)

catkin_package(
  CATKIN_DEPENDS
    soem
)

include_directories(
  include
  ${catkin_INCLUDE_DIRS}
)

add_library(rokubimini_flashloader_lib
  src/Flashloader.cpp
  include/rokubimini_flashloader/Flashloader.h
)

add_dependencies(rokubimini_flashloader_lib
  ${catkin_EXPORTED_TARGETS}
)

target_link_libraries(rokubimini_flashloader_lib
  ${catkin_LIBRARIES}
)

add_executable(rokubimini_flashloader
  src/rokubimini_flashloader.cpp
)

add_dependencies(rokubimini_flashloader
  ${catkin_EXPORTED_TARGETS}
)

target_link_libraries(rokubimini_flashloader
  rokubimini_flashloader_lib
  ${catkin_LIBRARIES}
)
