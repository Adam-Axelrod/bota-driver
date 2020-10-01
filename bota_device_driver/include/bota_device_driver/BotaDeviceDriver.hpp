#pragma once

#include <memory>

#include <any_node/any_node.hpp>

#include <rokubimini/Reading.hpp>
#include <rokubimini_manager/Manager.hpp>
#include <rokubimini_msgs/Reading.h>

namespace bota_device_driver
{
using namespace rokubimini;

class BotaDeviceDriver : public any_node::Node
{
public:
  using NodeHandlePtr = std::shared_ptr<ros::NodeHandle>;
  using RokubiminiReadingRos = rokubimini_msgs::Reading;
  using RokubiminiWrenchRos = geometry_msgs::WrenchStamped;
  using RokubiminiImuRos = sensor_msgs::Imu;
  using RokubiminiTemperatureRos = sensor_msgs::Temperature;

  BotaDeviceDriver() = delete;
  explicit BotaDeviceDriver(const NodeHandlePtr& nh);
  ~BotaDeviceDriver() override = default;

  bool init() override;
  void cleanup() override;
  bool update(const any_worker::WorkerEvent& event);

private:
  // Rokubimini* rokubimini_;
  std::unique_ptr<RokubiminiManager> rokubiminiManager_;

  using RokubiminiPublisherData = struct RokubiminiPublisherData
  {
    Rokubimini* rokubimini_;
    std::shared_ptr<ros::Publisher> readingPublisher_;

    std::shared_ptr<ros::Publisher> wrenchPublisher_;

    std::shared_ptr<ros::Publisher> imuPublisher_;

    std::shared_ptr<ros::Publisher> temperaturePublisher_;
    rokubimini::Reading reading_;
  };
  std::vector<RokubiminiPublisherData> rokubiminiPublishers_;
  NodeHandlePtr nh_;
  RokubiminiPublisherData initRokubiminiPublisher(Rokubimini* rokubimini);
};

}  // namespace bota_device_driver