set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
cmake_minimum_required(VERSION 2.8.3)
project(rokubimini_filters)

find_package(catkin REQUIRED COMPONENTS
  roscpp
)

catkin_package()

include_directories( ${catkin_INCLUDE_DIRS})


add_executable(dwt_filter_node src/dwt_filter.cpp)
target_link_libraries(dwt_filter_node ${catkin_LIBRARIES})
add_dependencies(dwt_filter_node ${catkin_EXPORTED_TARGETS})

