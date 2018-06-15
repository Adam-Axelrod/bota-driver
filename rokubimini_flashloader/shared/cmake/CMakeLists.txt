cmake_minimum_required(VERSION 2.8.3)
project(anydrive_flashloader)

set(CMAKE_CXX_STANDARD 11)

# soem
add_subdirectory(${PROJECT_SOURCE_DIR}/../../../external/openethercat_soem/shared/cmake soem)

set(anydrive_flashloader_PROJECT_DIR
  ${PROJECT_SOURCE_DIR}/../..
)

set(anydrive_flashloader_INCLUDE_DIRS
  ${anydrive_flashloader_PROJECT_DIR}/include
  ${soem_INCLUDE_DIRS}
)

set(anydrive_flashloader_LIBRARIES
  anydrive_flashloader
)

include_directories(
  ${anydrive_flashloader_INCLUDE_DIRS}
)

add_library(anydrive_flashloader
  ${anydrive_flashloader_PROJECT_DIR}/src/Flashloader.cpp
  ${anydrive_flashloader_PROJECT_DIR}/include/anydrive_flashloader/Flashloader.h
)

add_dependencies(anydrive_flashloader
  soem
)

target_link_libraries(anydrive_flashloader
  ${soem_LIBRARIES}
)

if(NOT ${CMAKE_PROJECT_NAME} STREQUAL ${PROJECT_NAME})
  set(anydrive_flashloader_INCLUDE_DIRS ${anydrive_flashloader_INCLUDE_DIRS} PARENT_SCOPE)
  set(anydrive_flashloader_LIBRARIES ${anydrive_flashloader_LIBRARIES} PARENT_SCOPE)
endif()
