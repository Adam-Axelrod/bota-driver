/*
 * PublisherRosTest.cpp
 *
 *  Created on: Jun 29, 2017
 *      Author: gehrinch
 */

#include <gtest/gtest.h>
#include <ros/ros.h>
#include <cosmo_ros/cosmo_ros.hpp>

#include "UnitTestShmMsg.hpp"

namespace cosmo_ros
{
class TestObject
{
public:
  void callback(const UnitTestShmMsg& msg)
  {
  }
};

}  // namespace cosmo_ros

TEST(PublisherRosTest, helper_methods)
{  // NOLINT
  ros::NodeHandle node_handle("~");

  using MsgShm = cosmo_ros::UnitTestShmMsg;
  using MsgRos = cosmo_ros::UnitTestRosMsg;

  auto pub = cosmo_ros::advertiseShmRos<MsgShm, MsgRos, cosmo_ros::ConversionTraits>(node_handle, "test", "/test");

  auto options = std::make_shared<cosmo_ros::PublisherRosOptions>("test", node_handle);
  auto options_pub = cosmo_ros::advertiseShmRos<MsgShm, MsgRos, cosmo_ros::ConversionTraits>(options);

  auto default_options = std::make_shared<cosmo_ros::PublisherRosOptions>("test", node_handle);
  default_options->topic_ = "haha";
  default_options->rosLatch_ = false;
  default_options->rosQueueSize_ = 1;
  auto default_pub =
      cosmo_ros::advertiseShmRos<MsgShm, MsgRos, cosmo_ros::ConversionTraits>("mypublisher", default_options);

  ASSERT_EQ(std::string{ "/test_cosmo_ros_node/my_topic" }, default_options->topic_);
  ASSERT_EQ(true, default_options->rosLatch_);
  ASSERT_EQ(99u, default_options->rosQueueSize_);
}

TEST(SubscriberRosTest, helper_methods)
{  // NOLINT
  ros::NodeHandle node_handle("~");

  using MsgShm = cosmo_ros::UnitTestShmMsg;
  using MsgRos = cosmo_ros::UnitTestRosMsg;

  cosmo_ros::TestObject test_obj;

  auto default_options = std::make_shared<cosmo_ros::SubscriberRosOptions<MsgShm>>(
      "/test", std::bind(&cosmo_ros::TestObject::callback, &test_obj, std::placeholders::_1), node_handle);
  default_options->topic_ = "haha";
  default_options->rosQueueSize_ = 1;

  auto default_pub =
      cosmo_ros::subscribeShmRos<MsgShm, MsgRos, cosmo_ros::ConversionTraits>("mysubscriber", default_options);

  ASSERT_EQ(std::string{ "/test_cosmo_ros_node/my_topic" }, default_options->topic_);
  ASSERT_EQ(77u, default_options->rosQueueSize_);
}
