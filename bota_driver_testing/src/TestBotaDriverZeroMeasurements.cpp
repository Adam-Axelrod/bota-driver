/**
 * @authors     Martin Wermelinger, Mike Karamousadakis
 * @affiliation BOTA SYS A.G.
 * @brief       Tests Command
 */

#include <gtest/gtest.h>
#include <geometry_msgs/msg/wrench_stamped.hpp>
#include <geometry_msgs/msg/wrench.hpp>
#include <rclcpp/rclcpp.hpp>

#define ASSERT_DOUBLE_NOT_NEAR(val1, val2, abs_error)                                                                  \
  ASSERT_PRED_FORMAT3(!::testing::internal::DoubleNearPredFormat, val1, val2, abs_error)

namespace bota_driver_testing
{
class BotaDriverTestZeroMeasurements : public ::testing::Test
{
protected:
  rclcpp::Node::SharedPtr nh_;
  rclcpp::Subscription<geometry_msgs::msg::WrenchStamped>::SharedPtr sub_;
  std::uint32_t msgCount_;
  geometry_msgs::msg::Wrench meanWrenchOffset_;
  std::string topicName_;
  int testDuration_;

  BotaDriverTestZeroMeasurements() : msgCount_(0)
  {
    nh_ = std::make_shared<rclcpp::Node>("bota_driver_test_zero_measurement");
    meanWrenchOffset_.force.x = 0;
    meanWrenchOffset_.force.y = 0;
    meanWrenchOffset_.force.z = 0;
    meanWrenchOffset_.torque.x = 0;
    meanWrenchOffset_.torque.y = 0;
    meanWrenchOffset_.torque.z = 0;
  }

  ~BotaDriverTestZeroMeasurements() override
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

public:
  void meanwrenchCallback(const geometry_msgs::msg::WrenchStamped::SharedPtr msg)
  {
    msgCount_++;
    meanWrenchOffset_.force.x += ((msg->wrench.force.x - meanWrenchOffset_.force.x) / msgCount_);
    meanWrenchOffset_.force.y += ((msg->wrench.force.y - meanWrenchOffset_.force.y) / msgCount_);
    meanWrenchOffset_.force.z += ((msg->wrench.force.z - meanWrenchOffset_.force.z) / msgCount_);
    meanWrenchOffset_.torque.x += ((msg->wrench.torque.x - meanWrenchOffset_.torque.x) / msgCount_);
    meanWrenchOffset_.torque.y += ((msg->wrench.torque.y - meanWrenchOffset_.torque.y) / msgCount_);
    meanWrenchOffset_.torque.z += ((msg->wrench.torque.z - meanWrenchOffset_.torque.z) / msgCount_);
  }
};

TEST_F(BotaDriverTestZeroMeasurements, ZeroMeasurements)
{
  SCOPED_TRACE("ZeroMeasurements");
  rclcpp::Time time_offset;
  nh_->declare_parameter<std::string>("topic_name");
  ASSERT_EQ(nh_->get_parameter<std::string>("topic_name", topicName_), true);

  sub_ = nh_->create_subscription<geometry_msgs::msg::WrenchStamped>(
      topicName_, 10, std::bind(&BotaDriverTestZeroMeasurements::meanwrenchCallback, this, std::placeholders::_1));

  nh_->declare_parameter<int>("test_duration");
  ASSERT_EQ(nh_->get_parameter<int>("test_duration", testDuration_), true);
  time_offset = nh_->get_clock()->now() + rclcpp::Duration(testDuration_, 0);
  while (rclcpp::ok() && nh_->get_clock()->now() < time_offset)
  {
    rclcpp::spin_some(nh_);
    if (HasFatalFailure())
    {
      FAIL() << "Fatal errors occurred.\n";
      return;
    }
  }
  EXPECT_GT(msgCount_, 0U);
  ASSERT_DOUBLE_NOT_NEAR(meanWrenchOffset_.force.x, 0.0, 1e-6);
  ASSERT_DOUBLE_NOT_NEAR(meanWrenchOffset_.force.y, 0.0, 1e-6);
  ASSERT_DOUBLE_NOT_NEAR(meanWrenchOffset_.force.z, 0.0, 1e-6);
  ASSERT_DOUBLE_NOT_NEAR(meanWrenchOffset_.torque.x, 0.0, 1e-10);
  ASSERT_DOUBLE_NOT_NEAR(meanWrenchOffset_.torque.y, 0.0, 1e-10);
  ASSERT_DOUBLE_NOT_NEAR(meanWrenchOffset_.torque.z, 0.0, 1e-10);
}

}  // namespace bota_driver_testing