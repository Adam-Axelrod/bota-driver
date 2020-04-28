#pragma once

#include <memory>

#include <any_node/any_node.hpp>
#include <cosmo_ros/cosmo_ros.hpp>

#include <rokubimini/Reading.hpp>
#include <rokubimini/Command.hpp>
#include <rokubimini_ethercat/RokubiminiEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiManagerEthercat.hpp>
#include <rokubimini_ethercat_msgs/Command.h>
#include <rokubimini_ethercat_msgs/Reading.h>
#include <rokubimini_ethercat_ros/ConversionTraits.hpp>

#include <any_measurements/Imu.hpp>
#include <any_measurements/Wrench.hpp>
#include "any_measurements_ros/ConversionTraits.hpp"

#include <any_msgs/Toggle.h>

namespace rokubimini_ethercat_cosmo {

using namespace rokubimini;
using namespace ethercat;

class RokubiminiEthercatCosmo : public any_node::Node {
public:
  using NodeHandlePtr = std::shared_ptr<ros::NodeHandle>;
  using RokubiminiReadingShm = Reading;
  using RokubiminiReadingRos = rokubimini_ethercat_msgs::Reading;
  using RokubiminiWrenchShm = Reading::WrenchType;
  using RokubiminiWrenchRos = geometry_msgs::WrenchStamped;
  using RokubiminiImuShm = Reading::ImuType;
  using RokubiminiImuRos = sensor_msgs::Imu;
  template <typename Msg_, typename MsgRos_>
  using WrenchImuConversionTraits = any_measurements_ros::ConversionTraits<Msg_, MsgRos_>;

  RokubiminiEthercatCosmo() = delete;
  explicit RokubiminiEthercatCosmo(NodeHandlePtr nh);
  ~RokubiminiEthercatCosmo() override = default;

  bool init() override;
  void cleanup() override;
  bool update(const any_worker::WorkerEvent& event);

private:
  RokubiminiEthercat* rokubimini_;
  std::unique_ptr<RokubiminiManagerEthercat> rokubiminiManager_;

  cosmo_ros::PublisherRosPtr<RokubiminiReadingShm, RokubiminiReadingRos, 
    rokubimini_ethercat_ros::ConversionTraits> readingPublisher_;

  cosmo_ros::PublisherRosPtr<RokubiminiWrenchShm, RokubiminiWrenchRos, 
    WrenchImuConversionTraits> wrenchPublisher_;

  cosmo_ros::PublisherRosPtr<RokubiminiImuShm, RokubiminiImuRos, 
    WrenchImuConversionTraits> imuPublisher_;

  rokubimini_ethercat_ros::ConversionTraits<rokubimini::Reading, rokubimini_ethercat_msgs::Reading> reading_converter_;

  rokubimini::Command command_;
  rokubimini::Reading reading_;
};

} // namespace rokubimini_ethercat_cosmo