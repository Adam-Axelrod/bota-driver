/**
 * @authors     Mike Karamousadakis
 * @affiliation BOTA SYS A.G.
 * @brief       Main test file
 */

#include <gtest/gtest.h>
#include <ros/time.h>
#include <ros/ros.h>

using ::testing::InitGoogleTest;

int main(int argc, char** argv)
{
  InitGoogleTest(&argc, argv);
  // ros::Time::init();
  ros::init(argc, argv, "rokubimini_cosmo_test");
  ros::NodeHandle nh;
  return RUN_ALL_TESTS();
}