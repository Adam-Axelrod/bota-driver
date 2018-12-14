#include <rokubimini_ethercat_cosmo/RokubiminiEthercatCosmo.hpp>
#include <ros/package.h>

namespace rokubimini_ethercat {

RokubiminiEthercatCosmo::RokubiminiEthercatCosmo(any_node::Node::NodeHandlePtr nh):
  RokubiminiEthercatDriverBase(nh)
{
}

bool RokubiminiEthercatCosmo::init()
{
  ROS_INFO("Init SensorNode ");

  // Starting the device involves:
  //  1. Retreiving the device info from the param server
  //  2. Attempting to establish communicaiton with the device

  // Define the device options
  std::string ns_prefix{"devices"};
  std::vector<std::string> devs{"rokubimini"}; // keep like this? TBD TODO

  //
  // TODO: what aboout namespace
  //
  std::string ns = ns_prefix + "/" + devs[0] + "/";

  // Read device specific parameters configuration
  //ifaceID_                   = param(ns + "configuration/iface_id", std::string{"GSeries"});


  MELO_INFO("[RokubiminiEthercatCosmo::init] Attempting to open and configure: ");

  // Connect to device
  // TODO this will need to be moved out

  rokubimini_.reset(new RokubiminiEthercatDriver(1, "Rokubimini"));
  bus_options_.reset( new tcan_ethercat::EtherCatBusOptions());
  std::string busName = param<std::string>("bus_name", "enp0s31f6");
  bus_options_->name_ = busName;//argv[1];
  bus_options_->mode_ = mode_;
  bus_.reset(new tcan_ethercat::EtherCatBus(std::move(bus_options_)));
  //bus_.addSlave(&rokubimini_);
  bus_->addSlave(rokubimini_.get()); // should be a shared pointer?

  if (!bus_manager_.addBus(bus_.get())) {
      MELO_ERROR_STREAM("Bus could not be added.");
  }

  if (!bus_->setupCommunication()) {
      MELO_ERROR_STREAM("Bus communication could not be setup.");
  }



  rokubimini_->initializeInterface();

  // To be used only for the configuration of the sensor when manufactured
//  rokubimini_->setSdodata();

  // DO NOT use together with setSdodata();
//  rokubimini_->getSdodata();

  txDatagram.resize(68);
  txDatagram.setZero();

  // Setup outbound communication interfaces
  std::string topicname{"wrench"};
  //publisher_ = getNodeHandle().advertise<geometry_msgs::WrenchStamped>(topicname, 100);

  // Setup sensor readings output stream
  auto optionsWrenchReadings = std::make_shared<cosmo_ros::PublisherRosOptions>(topicname, getNodeHandle());
  optionsWrenchReadings->rosQueueSize_ = 10;
  optionsWrenchReadings->rosLatch_ = false;
  optionsWrenchReadings->autoPublishRos_ = true;
  wrenchPublisher_ = cosmo_ros::advertiseShmRos<WrenchReadingsShm, WrenchReadingsRos, any_measurements_ros::ConversionTraits>("forcetorque_readings", optionsWrenchReadings);

  auto optionsImu = std::make_shared<cosmo_ros::PublisherRosOptions>(topicname, getNodeHandle());
  optionsImu->rosQueueSize_ = 10;
  optionsImu->rosLatch_ = false;
  optionsImu->autoPublishRos_ = true;
  imuPublisher_ = cosmo_ros::advertiseShmRos<ImuShm, ImuRos, any_measurements_ros::ConversionTraits>("forcetorque_readings_imu", optionsImu);

  serviceReset_ = getNodeHandle().advertiseService("reset", &RokubiminiEthercatCosmo::reset, this);
  addWorker("RokubiminiEthercatCosmo::updateWorker", param<double>("time_step", 0.1), &RokubiminiEthercatCosmo::update, this);

  ROS_INFO("Initialized.");
  return true;
}

bool RokubiminiEthercatCosmo::reset(std_srvs::Trigger::Request& req,
                       std_srvs::Trigger::Response& res)
{
  // TODO: must implement a reset procedure  bool result = driver_.storeSensorOffset();
  res.success = true;

  return true;
}

bool RokubiminiEthercatCosmo::update(const any_worker::WorkerEvent& event)
{
  //if (.isConnected())
  {


    if (mode_ != tcan::BusOptions::Mode::Asynchronous) {
        bus_manager_.readMessagesSynchronous();
        bus_manager_.sanityCheckSynchronous();

    }
//    rxDatagram = rokubimini_->setOutdata();
    rxDatagram.resize(68);
    rxDatagram.setZero();
    rokubimini_->parseOutdata(rxDatagram);
    bus_->sendMessage(1,{rxDatagram, txDatagram});



    // as an alternative, sendMessage(..) can be used, if emplacing the
    // message is not appropriate

    if (txDatagram.getData()) {
       rokubimini_->parseIndata(txDatagram);

    
      // Retreive measurements
      rokubimini_->getWrench(wrenchReadings_);
      rokubimini_->getImu(imuReadings_);

      // Publish output streams
      wrenchPublisher_->publish(wrenchReadings_);
      imuPublisher_->publish(imuReadings_);

    }


    if (mode_ != tcan::BusOptions::Mode::Asynchronous) {
        bus_manager_.writeMessagesSynchronous();
    }

  }


  return true;
}

void RokubiminiEthercatCosmo::cleanup()
{

}

}
