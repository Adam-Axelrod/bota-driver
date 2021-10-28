cmake_minimum_required(VERSION 3.5.1)
project(bota_driver_testing)

if (NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif ()
if (CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif ()

option(BUILD_HW_TESTS "Build the hardware tests" OFF)

find_package(ament_cmake REQUIRED)
find_package(ament_cmake_gtest REQUIRED)
find_package(ros_testing REQUIRED)
find_package(bota_node REQUIRED)
find_package(rokubimini REQUIRED)
find_package(rokubimini_serial REQUIRED)
find_package(rokubimini_ethercat REQUIRED)
find_package(rokubimini_bus_manager REQUIRED)
find_package(rcl_interfaces REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rokubimini_msgs REQUIRED)

set(dependencies bota_node rokubimini rokubimini_serial rokubimini_ethercat rokubimini_bus_manager rcl_interfaces rokubimini_msgs)

install(DIRECTORY config launch
  DESTINATION share/${PROJECT_NAME}
)

if(BUILD_TESTING)
  if(BUILD_HW_TESTS)
#    include_directories(${catkin_INCLUDE_DIRS})
    find_package(ament_lint_auto REQUIRED)
    ament_lint_auto_find_test_dependencies()

#    add_ros_test(
##      ${PROJECT_NAME}_boot_sync
#      launch/${PROJECT_NAME}_boot_sync.test.py
##      src/main.cpp
##      src/TestBotaDriverBoot.cpp
#      TIMEOUT "30"
#    )
#    add_rostest_gtest(
#        ${PROJECT_NAME}_boot_sync
#        launch/${PROJECT_NAME}_boot_sync.test
#        src/main.cpp
#        src/TestBotaDriverBoot.cpp
#    )
    add_ros_test(
        launch/${PROJECT_NAME}_boot_async.test.py
    )
    add_ros_test(
        launch/${PROJECT_NAME}_boot_sync.test.py
    )
    add_ros_test(
        launch/${PROJECT_NAME}_reset_service_async.test.py
    )
    add_ros_test(
        launch/${PROJECT_NAME}_reset_service_sync.test.py
    )
    add_ros_test(
        launch/${PROJECT_NAME}_zero_measurements_async.test.py
    )
    add_ros_test(
        launch/${PROJECT_NAME}_zero_measurements_sync.test.py
    )
    add_ros_test(
        launch/${PROJECT_NAME}_ft_offsets_async.test.py
    )
    add_ros_test(
        launch/${PROJECT_NAME}_ft_offsets_sync.test.py
    )

    ament_add_gtest_executable(${PROJECT_NAME}_boot
            src/main.cpp
            src/TestBotaDriverBoot.cpp)
    ament_target_dependencies(${PROJECT_NAME}_boot
            ${dependencies}
            )

    ament_add_gtest_executable(${PROJECT_NAME}_reset_service
            src/main.cpp
            src/TestBotaDriverResetService.cpp)
    ament_target_dependencies(${PROJECT_NAME}_reset_service
            ${dependencies}
            )

    ament_add_gtest_executable(${PROJECT_NAME}_zero_measurement
            src/main.cpp
            src/TestBotaDriverZeroMeasurements.cpp)
    ament_target_dependencies(${PROJECT_NAME}_zero_measurement
            ${dependencies}
            )

    ament_add_gtest_executable(${PROJECT_NAME}_ft_offsets
            src/main.cpp
            src/TestBotaDriverFTOffsets.cpp)
    ament_target_dependencies(${PROJECT_NAME}_ft_offsets
            ${dependencies}
            )
#    target_link_libraries(${PROJECT_NAME}_boot_async moveit_kdl_kinematics_plugin)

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
#    add_ros_test(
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

    install(DIRECTORY launch DESTINATION share/${PROJECT_NAME})

    install(TARGETS ${PROJECT_NAME}_boot DESTINATION lib/${PROJECT_NAME})
    install(TARGETS ${PROJECT_NAME}_reset_service DESTINATION lib/${PROJECT_NAME})
    install(TARGETS ${PROJECT_NAME}_zero_measurement DESTINATION lib/${PROJECT_NAME})
    install(TARGETS ${PROJECT_NAME}_ft_offsets DESTINATION lib/${PROJECT_NAME})

  endif()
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
#  ament_target_dependencies(${PROJECT_NAME}_zero_measurements_sync
#          ${dependencies})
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