/**
 * @authors     Mike Karamousadakis
 * @affiliation BOTA SYS A.G.
 * @brief       Tests Command
 */

#include <gtest/gtest.h>

#include <rokubimini_cosmo/RokubiminiCosmo.hpp>

#include <rosgraph_msgs/Log.h>
#include <ros/ros.h>
#include <ros/connection_manager.h>

namespace rokubimini_cosmo
{
class RokubiminiCosmoTest : public ::testing::Test
{
protected:
  ros::Subscriber sub;
  ros::Publisher pub;
  ros::NodeHandle nh;
  RokubiminiCosmoTest()
  {
  }

  ~RokubiminiCosmoTest() override
  {
    // You can do clean-up work that doesn't throw exceptions here.
  }

  // If the constructor and destructor are not enough for setting up
  // and cleaning up each test, you can define the following methods:

  void SetUp() override
  {
    // Code here will be called immediately after the constructor (right
    // before each test).
  }

  void TearDown() override
  {
    // Code here will be called immediately after each test (right
    // before the destructor).
  }
};
void RosoutCallback(const rosgraph_msgs::Log::ConstPtr& msg)
{
  // Check that the message has not type ERROR || FATAL and the sender node is not rokubimini.
  ASSERT_NE((msg->level == rosgraph_msgs::Log::ERROR || msg->level == rosgraph_msgs::Log::FATAL) &&
                msg->name == "/rokubimini",
            true);
}

TEST_F(RokubiminiCosmoTest, NoErrorsInBoot)
{
  SCOPED_TRACE("NoErrorsInBoot");
  sub = nh.subscribe("/rosout", 1000, &rokubimini_cosmo::RosoutCallback);
  EXPECT_EQ(sub.getNumPublishers(), 1U);
  //   30 seconds delay
  ros::Time time_after_boot = ros::Time::now() + ros::Duration(30);
  while (ros::ok() && ros::Time::now() < time_after_boot)
  {
    ros::spinOnce();
    if (HasFatalFailure())
    {
      FAIL() << "There were errors in the boot process.\nReceived message from rokubimini node with type ERROR or "
                "FATAL.";
      return;
    }
  }
  ros::shutdown();
}

}  // namespace rokubimini_cosmo
