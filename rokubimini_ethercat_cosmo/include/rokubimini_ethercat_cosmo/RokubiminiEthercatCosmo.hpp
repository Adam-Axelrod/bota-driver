#ifndef _ROKUBIMINI_ETHERCAT_ROS_HPP_
#define _ROKUBIMINI_ETHERCAT_ROS_HPP_

#include <any_node/any_node.hpp>
#include <any_measurements_ros/any_measurements_ros.hpp>
#include <any_measurements/Wrench.hpp>
#include <any_msgs/State.h>
#include <any_msgs/Toggle.h>
#include <rokubimini_ethercat_driver/rokubimini_ethercat_driver.hpp>
#include <geometry_msgs/WrenchStamped.h>
#include <ros/ros.h>
#include <std_srvs/Trigger.h>

#include <tcan_ethercat/EtherCatBus.hpp>
#include <tcan_ethercat/EtherCatBusManager.hpp>

namespace rokubimini_ethercat{

class RokubiminiEthercatCosmo : public any_node::Node
{
  public:
    RokubiminiEthercatCosmo() = delete;
    RokubiminiEthercatCosmo(any_node::Node::NodeHandlePtr nh);
    ~RokubiminiEthercatCosmo() = default;

    // any_node adaptee interface
    void init() override;
    void cleanup() override;
    bool update(const any_worker::WorkerEvent& event) override;

    // Define types for the base node and ROS node handle
    //using RokubiminiEthercatCosmo = any_node::Node;
    using NodeHandlePtr = std::shared_ptr<ros::NodeHandle>;
    using RokubiminiEthercatDriverBase = any_node::Node;

  protected:
    bool reset(std_srvs::Trigger::Request& req,
           std_srvs::Trigger::Response& res);

  private:
    // Bus related, to be moved in the future
    std::unique_ptr<tcan_ethercat::EtherCatBusOptions> bus_options_;
    std::shared_ptr<tcan_ethercat::EtherCatBus> bus_;
    tcan_ethercat::EtherCatBusManager bus_manager_;
    //std::string <tcan::BusOptions("name").name_> name_;// = tcan::BusOptions::BusOptions();
    const tcan::BusOptions::Mode mode_ = tcan::BusOptions::Mode::Synchronous;

    // Sensor
    std::shared_ptr<rokubimini_ethercat_driver> rokubimini_;
    tcan_ethercat::EtherCatDatagram txDatagram, rxDatagram;

    //! The system-side ROS publisher
    ros::Publisher publisher_;

    //! ROS service to reset operation of the sensor
    ros::ServiceServer serviceReset_;
};

}

#endif
