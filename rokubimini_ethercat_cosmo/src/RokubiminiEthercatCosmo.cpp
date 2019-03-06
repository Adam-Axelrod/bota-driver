#include <rokubimini_ethercat_cosmo/RokubiminiEthercatCosmo.hpp>

#include <message_logger/message_logger.hpp>

#include <rokubimini/calibration/SensorCalibration.hpp>
#include <rokubimini_ethercat/setup/SetupEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiEthercatSlave.hpp>

namespace rokubimini_ethercat_cosmo {

RokubiminiEthercatCosmo::RokubiminiEthercatCosmo(any_node::Node::NodeHandlePtr nh):
  any_node::Node(nh)
{
}

bool RokubiminiEthercatCosmo::init() {
  const bool isStandalone = false;
  const bool installSignalHandler = false;
  const double timeStep = param<double>("time_step", 0.01);
  const std::string setupFile = param<std::string>("rokubimini_setup_file", "");

  calibrationServer_ = advertiseService("calibrate", "calibrate", &RokubiminiEthercatCosmo::calibrateCb, this);

  rokubiminiManager_ = std::make_unique<RokubiminiManagerEthercat>(isStandalone, installSignalHandler, timeStep);

  if(!rokubiminiManager_->loadSetup(setupFile)) {
    MELO_ERROR_STREAM("Could not load setup file");
  }

  rokubimini_ = std::shared_ptr<RokubiminiEthercat>(rokubiminiManager_->getRokubimini("ROKUB"));
  if(!rokubiminiManager_->startup()) {
    MELO_WARN_STREAM("Manager could not startup");
    return false;
  }

  auto pubOptions = std::make_shared<cosmo_ros::PublisherRosOptions>("forcetorque_readings", getNodeHandle());
  pubOptions->rosQueueSize_ = 10;
  pubOptions->rosLatch_ = false;
  pubOptions->autoPublishRos_ = true;
  readingPublisher_ = cosmo_ros::advertiseShmRos<RokubiminiReadingShm, RokubiminiReadingRos, 
                      rokubimini_ethercat_ros::ConversionTraits>("forcetorque_readings", pubOptions);

  any_worker::WorkerOptions options;
  options.callback_ = std::bind(&RokubiminiEthercatCosmo::update, this, std::placeholders::_1);
  options.defaultPriority_ = 10; // this has high priority
  options.name_ = "RokubiminiEthercatCosmo::updateWorker";
  options.timeStep_ = timeStep;

  MELO_WARN_STREAM("waiting for state");
  //operational

  // rokubimini_->setState(EC_STATE_PRE_OP);
  // if(!rokubimini_->waitForState(EC_STATE_PRE_OP)) {
  //   MELO_WARN_STREAM("EC_STATE_PRE_OP state NOT reached");
  // } 

  

  // rokubimini_->setState(EC_STATE_SAFE_OP);
  // if(!rokubimini_->waitForState(EC_STATE_SAFE_OP)) {
  //   MELO_WARN_STREAM("EC_STATE_PRE_OP state NOT reached");
  // } 


  // rokubimini_->setState(EC_STATE_OPERATIONAL);
  // if(!rokubimini_->waitForState(EC_STATE_OPERATIONAL)) {
  //   MELO_WARN_STREAM("EC_STATE_PRE_OP state NOT reached");
  // }

  // rokubimini_->setLoadOffset(Eigen::Matrix<double, 6, 1>::Zero());

  rokubimini::configuration::SensorConfiguration sensorConfig;
  sensorConfig.setImuActive(1);
  rokubimini_->setSensorConfiguration(sensorConfig);

  setCalibration();

  MELO_WARN_STREAM("STARTING WORKER");

  if (!this->addWorker(options)) {
    MELO_ERROR_STREAM("[RokubiminiEthercatCosmo] Worker " << options.name_ << "could not be added!");
    return false;
  }

  MELO_INFO_STREAM("Successfully setup RokubiminiEthercatCosmo");

  return true;
}

bool RokubiminiEthercatCosmo::update(const any_worker::WorkerEvent& event) {
  rokubiminiManager_->updateCommunicationManagerReadMessages();
  rokubiminiManager_->updateProcessReadings();
  rokubimini_->stageCommand(command_);
  rokubiminiManager_->updateSendStagedCommands();
  rokubiminiManager_->updateCommunicationManagerWriteMessages();
  rokubimini_->getReading(reading_);

  readingPublisher_->publish(reading_); 
  return true;
}

void RokubiminiEthercatCosmo::cleanup() {
  rokubiminiManager_->shutdown();
}

bool RokubiminiEthercatCosmo::calibrateCb(any_msgs::Toggle::Request& req, any_msgs::Toggle::Response& res) {
  MELO_INFO_STREAM("[AnydriveLowLevelController]: Setting acceleration range");
  // setCalibration();
  setAccelerationRange();
  setAngularRateRange();
  rokubimini_->setLoadOffset(Eigen::Matrix<double, 6, 1>::Zero());
  return true;
}

void RokubiminiEthercatCosmo::setCalibration() {
  rokubimini::calibration::SensorCalibration sensorCalibration;
  sensorCalibration.getCalibrationMatrix()(0,0) = -0.0120389;
  sensorCalibration.getCalibrationMatrix()(0,1) = 0.0206676;
  sensorCalibration.getCalibrationMatrix()(0,2) = 0.0011164;
  sensorCalibration.getCalibrationMatrix()(0,3) = 0.0010681;
  sensorCalibration.getCalibrationMatrix()(0,4) = 0.0006295;
  sensorCalibration.getCalibrationMatrix()(0,5) = 0.0002029;
  sensorCalibration.getCalibrationMatrix()(1,0) = -0.0109678;
  sensorCalibration.getCalibrationMatrix()(1,1) = -0.0207696;
  sensorCalibration.getCalibrationMatrix()(1,2) = -0.0004745;
  sensorCalibration.getCalibrationMatrix()(1,3) = -0.0010578;
  sensorCalibration.getCalibrationMatrix()(1,4) = 0.0005841;
  sensorCalibration.getCalibrationMatrix()(1,5) = 0.0001810;
  sensorCalibration.getCalibrationMatrix()(2,0) = 0.0217535;
  sensorCalibration.getCalibrationMatrix()(2,1) = -0.0005980;
  sensorCalibration.getCalibrationMatrix()(2,2) = -0.0002701;
  sensorCalibration.getCalibrationMatrix()(2,3) = -0.0000395;
  sensorCalibration.getCalibrationMatrix()(2,4) = -0.0011409;
  sensorCalibration.getCalibrationMatrix()(2,5) = 0.0001944;
  sensorCalibration.getCalibrationMatrix()(3,0) = 0.0155252;
  sensorCalibration.getCalibrationMatrix()(3,1) = 0.0100866;
  sensorCalibration.getCalibrationMatrix()(3,2) = -0.0148265;
  sensorCalibration.getCalibrationMatrix()(3,3) = 0.0003659;
  sensorCalibration.getCalibrationMatrix()(3,4) = -0.0005838;
  sensorCalibration.getCalibrationMatrix()(3,5) = 0.0000055;
  sensorCalibration.getCalibrationMatrix()(4,0) = -0.0169726;
  sensorCalibration.getCalibrationMatrix()(4,1) = 0.0114251;
  sensorCalibration.getCalibrationMatrix()(4,2) = -0.0146247;
  sensorCalibration.getCalibrationMatrix()(4,3) = 0.0004339;
  sensorCalibration.getCalibrationMatrix()(4,4) = 0.0006094;
  sensorCalibration.getCalibrationMatrix()(4,5) = 0.0000011;
  sensorCalibration.getCalibrationMatrix()(5,0) = -0.0001013;
  sensorCalibration.getCalibrationMatrix()(5,1) = -0.0197085;
  sensorCalibration.getCalibrationMatrix()(5,2) = -0.0146952;
  sensorCalibration.getCalibrationMatrix()(5,3) = -0.0007251;
  sensorCalibration.getCalibrationMatrix()(5,4) = -0.0000145;
  sensorCalibration.getCalibrationMatrix()(5,5) = -0.0000077;

  rokubimini_->setSensorCalibration(sensorCalibration);
}

void RokubiminiEthercatCosmo::setAccelerationRange() {
  rokubimini_->setAccelerationRange(2); 
}

void RokubiminiEthercatCosmo::setAngularRateRange() {
  rokubimini_->setAngularRateRange(2); 
}

} // namespace rokubimini_ethercat_cosmo
