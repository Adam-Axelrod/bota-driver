#include <rokubimini_ethercat_ros/rokubimini_ethercat_ros.hpp>
#include <ros/package.h>



namespace rokubimini_ethercat {

rokubimini_ethercat_ros_node::rokubimini_ethercat_ros_node(any_node::Node::NodeHandlePtr nh):
  RokubiminiEthercatDriverBase(nh)
{
}

rokubimini_ethercat_ros_node::~rokubimini_ethercat_ros_node()
{
}

void rokubimini_ethercat_ros_node::init()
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


  MELO_INFO("[rokubimini_ethercat_ros_node::init] Attempting to open and configure: ");

  // Connect to device
  // TODO this will need to be moved out

  rokubimini_.reset(new rokubimini_ethercat_driver(1, "Rokubimini"));
  bus_options_.reset( new tcan_ethercat::EtherCatBusOptions());
  bus_options_->name_ = "enp0s31f6" ;//argv[1];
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

  txDatagram.resize(8);
  txDatagram.setZero();

  // Setup outbound communication interfaces
  std::string topicname{"wrench"};
  publisher_ = getNodeHandle().advertise<geometry_msgs::WrenchStamped>(topicname, 100);
  serviceReset_ = getNodeHandle().advertiseService("reset", &rokubimini_ethercat_ros_node::reset, this);
  ROS_INFO("Initialized.");
}

bool rokubimini_ethercat_ros_node::reset(std_srvs::Trigger::Request& req,
                       std_srvs::Trigger::Response& res)
{
  // TODO: must implement a reset procedure  bool result = driver_.storeSensorOffset();
  res.success = true;

  return true;
}

bool rokubimini_ethercat_ros_node::update(const any_worker::WorkerEvent& event)
{
  //if (.isConnected())
  {


    if (mode_ != tcan::BusOptions::Mode::Asynchronous) {
        bus_manager_.readMessagesSynchronous();
        bus_manager_.sanityCheckSynchronous();

    }
    rxDatagram = rokubimini_->setOutdata();
    bus_->sendMessage(1,{rxDatagram, txDatagram});



    // as an alternative, sendMessage(..) can be used, if emplacing the
    // message is not appropriate

    if (txDatagram.getData()) {
       rokubimini_->parseIndata(txDatagram);

    }


    if (mode_ != tcan::BusOptions::Mode::Asynchronous) {
        bus_manager_.writeMessagesSynchronous();
    }

  }
/*  else if ()
  {

    }
  }*/

  return true;
}

void rokubimini_ethercat_ros_node::cleanup()
{

  publisher_.shutdown();
}

}
