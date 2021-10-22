cmake_minimum_required(VERSION 3.5.1)
project(bota_driver_testing)

if (NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif ()
if (CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif ()

option(BUILD_HW_TESTS "Build the hardware tests" OFF)

find_package(ament_cmake REQUIRED)
find_package(bota_node REQUIRED)
find_package(rokubimini REQUIRED)
find_package(rokubimini_serial REQUIRED)
find_package(rokubimini_ethercat REQUIRED)
find_package(rokubimini_bus_manager REQUIRED)
find_package(rosgraph_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rokubimini_msgs REQUIRED)

set(dependencies bota_node rokubimini rokubimini_serial rokubimini_ethercat rokubimini_bus_manager rosgraph_msgs rokubimini_msgs)

install(DIRECTORY config launch
  DESTINATION share/${PROJECT_NAME}
)

if(CATKIN_ENABLE_TESTING)
#  if(BUILD_HW_TESTS)
#    include_directories(${catkin_INCLUDE_DIRS})
#    add_rostest_gtest(
#        ${PROJECT_NAME}_boot_sync
#        launch/${PROJECT_NAME}_boot_sync.test
#        src/main.cpp
#        src/TestBotaDriverBoot.cpp
#    )
#    add_rostest_gtest(
#        ${PROJECT_NAME}_boot_async
#        launch/${PROJECT_NAME}_boot_async.test
#        src/main.cpp
#        src/TestBotaDriverBoot.cpp
#    )
#    add_rostest_gtest(
#        ${PROJECT_NAME}_reset_service_sync
#        launch/${PROJECT_NAME}_reset_service_sync.test
#        src/main.cpp
#        src/TestBotaDriverResetService.cpp
#    )
#    add_rostest_gtest(
#        ${PROJECT_NAME}_reset_service_async
#        launch/${PROJECT_NAME}_reset_service_async.test
#        src/main.cpp
#        src/TestBotaDriverResetService.cpp
#    )
#    add_rostest_gtest(
#        ${PROJECT_NAME}_ft_offsets_sync
#        launch/${PROJECT_NAME}_ft_offsets_sync.test
#        src/main.cpp
#        src/TestBotaDriverFTOffsets.cpp
#    )
#    add_rostest_gtest(
#        ${PROJECT_NAME}_ft_offsets_async
#        launch/${PROJECT_NAME}_ft_offsets_async.test
#        src/main.cpp
#        src/TestBotaDriverFTOffsets.cpp
#    )
#    add_rostest_gtest(
#        ${PROJECT_NAME}_zero_measurements_sync
#        launch/${PROJECT_NAME}_zero_measurements_sync.test
#        src/main.cpp
#        src/TestBotaDriverZeroMeasurements.cpp
#    )
#    add_rostest_gtest(
#        ${PROJECT_NAME}_zero_measurements_async
#        launch/${PROJECT_NAME}_zero_measurements_async.test
#        src/main.cpp
#        src/TestBotaDriverZeroMeasurements.cpp
#    )
#    add_rostest(launch/${PROJECT_NAME}_param_sync.test)
#    add_rostest(launch/${PROJECT_NAME}_param_async.test)
#    add_rostest(launch/${PROJECT_NAME}_hz_512_sync.test)
#    add_rostest(launch/${PROJECT_NAME}_hz_512_async.test)
#    add_rostest(launch/${PROJECT_NAME}_hz_256_sync.test)
#    add_rostest(launch/${PROJECT_NAME}_hz_256_async.test)
#    add_rostest(launch/${PROJECT_NAME}_hz_128_sync.test)
#    add_rostest(launch/${PROJECT_NAME}_hz_128_async.test)
#    add_rostest(launch/${PROJECT_NAME}_hz_64_sync.test)
#    add_rostest(launch/${PROJECT_NAME}_hz_64_async.test)
#  endif()
endif()
#if(TARGET ${PROJECT_NAME}_boot_sync)
#  target_link_libraries(
#    ${PROJECT_NAME}_boot_sync
#    ${catkin_LIBRARIES}
#  )
#endif()
#if(TARGET ${PROJECT_NAME}_boot_async)
#  target_link_libraries(
#    ${PROJECT_NAME}_boot_async
#    ${catkin_LIBRARIES}
#  )
#endif()
#if(TARGET ${PROJECT_NAME}_reset_service_sync)
#  target_link_libraries(
#    ${PROJECT_NAME}_reset_service_sync
#    ${catkin_LIBRARIES}
#  )
#endif()
#if(TARGET ${PROJECT_NAME}_reset_service_async)
#  target_link_libraries(
#    ${PROJECT_NAME}_reset_service_async
#    ${catkin_LIBRARIES}
#  )
#endif()
#if(TARGET ${PROJECT_NAME}_ft_offsets_sync)
#  target_link_libraries(
#    ${PROJECT_NAME}_ft_offsets_sync
#    ${catkin_LIBRARIES}
#  )
#endif()
#if(TARGET ${PROJECT_NAME}_ft_offsets_async)
#  target_link_libraries(
#    ${PROJECT_NAME}_ft_offsets_async
#    ${catkin_LIBRARIES}
#  )
#endif()
#if(TARGET ${PROJECT_NAME}_zero_measurements_sync)
#  target_link_libraries(
#    ${PROJECT_NAME}_zero_measurements_sync
#    ${catkin_LIBRARIES}
#  )
#endif()
#if(TARGET ${PROJECT_NAME}_zero_measurements_async)
#  target_link_libraries(
#    ${PROJECT_NAME}_zero_measurements_async
#    ${catkin_LIBRARIES}
#  )
#endif()
#find_package(cmake_clang_tools QUIET)
#if(cmake_clang_tools_FOUND)
#  add_clang_tooling(
#    TARGET
#    ${PROJECT_NAME}
#    test_${PROJECT_NAME}
#    SOURCE_DIRS
#    ${CMAKE_CURRENT_SOURCE_DIR}/src
#    CF_FIX)
#endif(cmake_clang_tools_FOUND)

ament_export_dependencies(${dependencies})
ament_package()