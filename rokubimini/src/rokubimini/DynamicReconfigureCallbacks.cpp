
// rokubimini
#include <rokubimini/Rokubimini.hpp>
namespace rokubimini
{
void Rokubimini::setParams()
{
  // create new NodeHandle to lessen the complexity
  ros::NodeHandle nh("~/" + name_);
  // reset ddynamic_reconfigure server with new NodeHandle
  ddr_.reset(new ddynamic_reconfigure::DDynamicReconfigure(nh));

  if (configuration_.hasForceTorqueFilter())
  {
    // set sinc_filter_size in Parameter Server and expose it in Dynamic Reconfigure Server
    auto sinc_filter_size = configuration_.getForceTorqueFilter().getSincFilterSize();
    nh.setParam("force_torque_filter/sinc_filter_size", sinc_filter_size);
    ddr_->registerVariable<int>("force_torque_filter/sinc_filter_size", sinc_filter_size,
                                boost::bind(&Rokubimini::sincFilterSizeCb, this, _1), "Sinc Filter Size", 0, 4096);
    // set chop_enable in Parameter Server and expose it in Dynamic Reconfigure Server
    auto chop_enable = configuration_.getForceTorqueFilter().getChopEnable();
    nh.setParam("force_torque_filter/chop_enable", chop_enable);
    ddr_->registerVariable<bool>("force_torque_filter/chop_enable", chop_enable,
                                 boost::bind(&Rokubimini::chopEnableCb, this, _1), "Chop Enable");
    // set skip_enable in Parameter Server and expose it in Dynamic Reconfigure Server
    auto skip_enable = configuration_.getForceTorqueFilter().getSkipEnable();
    nh.setParam("force_torque_filter/fir_disable", skip_enable);
    ddr_->registerVariable<bool>("force_torque_filter/fir_disable", skip_enable,
                                 boost::bind(&Rokubimini::skipEnableCb, this, _1), "Skip Enable");
    // set fast_enable in Parameter Server and expose it in Dynamic Reconfigure Server
    auto fast_enable = configuration_.getForceTorqueFilter().getFastEnable();
    nh.setParam("force_torque_filter/fast_enable", fast_enable);
    ddr_->registerVariable<bool>("force_torque_filter/fast_enable", fast_enable,
                                 boost::bind(&Rokubimini::fastEnableCb, this, _1), "Fast Enable");
    setForceTorqueFilter(configuration_.getForceTorqueFilter());
  }
  if (configuration_.hasImuAccelerationFilter())
  {
    auto imu_acceleration_filter = static_cast<int>(configuration_.getImuAccelerationFilter());
    nh.setParam("imu_acceleration_filter", imu_acceleration_filter);
    ddr_->registerVariable<int>("imu_acceleration_filter", imu_acceleration_filter,
                                boost::bind(&Rokubimini::imuAccelerationFilterCb, this, _1), "IMU Acceleration Filter",
                                1, 7);
    setAccelerationFilter(configuration_.getImuAccelerationFilter());
  }
  if (configuration_.hasImuAngularRateFilter())
  {
    auto imu_angular_rate_filter = static_cast<int>(configuration_.getImuAngularRateFilter());
    nh.setParam("imu_angular_rate_filter", imu_angular_rate_filter);
    ddr_->registerVariable<int>("imu_angular_rate_filter", imu_angular_rate_filter,
                                boost::bind(&Rokubimini::imuAngularRateFilterCb, this, _1), "IMU Angular Rate Filter",
                                0, 3);
    setAngularRateFilter(configuration_.getImuAngularRateFilter());
  }
  if (configuration_.hasImuAccelerationRange())
  {
    auto imu_acceleration_range = static_cast<int>(configuration_.getImuAccelerationRange());
    nh.setParam("imu_acceleration_range", imu_acceleration_range);
    ddr_->registerVariable<int>("imu_acceleration_range", imu_acceleration_range,
                                boost::bind(&Rokubimini::imuAccelerationRangeCb, this, _1), "IMU Acceleration Range", 0,
                                3);
    setAccelerationRange(configuration_.getImuAccelerationRange());
  }
  if (configuration_.hasImuAngularRateRange())
  {
    auto imu_angular_rate_range = static_cast<int>(configuration_.getImuAngularRateRange());
    nh.setParam("imu_angular_rate_range", imu_angular_rate_range);
    ddr_->registerVariable<int>("imu_angular_rate_range", imu_angular_rate_range,
                                boost::bind(&Rokubimini::imuAngularRateRangeCb, this, _1), "IMU Angular Rate Range", 0,
                                3);
    setAngularRateRange(configuration_.getImuAngularRateRange());
  }
  if (configuration_.hasSensorConfiguration())
  {
    auto calibration_matrix_active = configuration_.getSensorConfiguration().getCalibrationMatrixActive();
    nh.setParam("sensor_configuration/calibration_matrix_active", calibration_matrix_active);
    ddr_->registerVariable<bool>("calibration_matrix_active", calibration_matrix_active,
                                 boost::bind(&Rokubimini::calibrationMatrixActiveCb, this, _1),
                                 "Calibration Matrix Active");
    auto temperature_compensation_active = configuration_.getSensorConfiguration().getTemperatureCompensationActive();
    nh.setParam("sensor_configuration/temperature_compensation_active", temperature_compensation_active);
    ddr_->registerVariable<bool>("temperature_compensation_active", temperature_compensation_active,
                                 boost::bind(&Rokubimini::temperatureCompensationActiveCb, this, _1),
                                 "Temperature Compensation Active");
    auto imu_active = configuration_.getSensorConfiguration().getImuActive();
    nh.setParam("sensor_configuration/imu_active", imu_active);
    ddr_->registerVariable<int>("imu_active", imu_active, boost::bind(&Rokubimini::imuActiveCb, this, _1), "IMU Active",
                                0, 3);
    auto coordinate_system_active = configuration_.getSensorConfiguration().getCoordinateSystemConfigurationActive();
    nh.setParam("sensor_configuration/coordinate_system_active", coordinate_system_active);
    ddr_->registerVariable<bool>("coordinate_system_active", coordinate_system_active,
                                 boost::bind(&Rokubimini::coordinateSystemConfigurationActiveCb, this, _1),
                                 "Coordinate System Configuration Active");
    auto inertia_compensation_active = configuration_.getSensorConfiguration().getInertiaCompensationActive();
    nh.setParam("sensor_configuration/inertia_compensation_active", inertia_compensation_active);
    ddr_->registerVariable<int>("inertia_compensation_active", inertia_compensation_active,
                                boost::bind(&Rokubimini::inertiaCompensationActiveCb, this, _1),
                                "Inertia Compensation Active", 0, 3);
    auto orientation_estimation_active = configuration_.getSensorConfiguration().getOrientationEstimationActive();
    nh.setParam("sensor_configuration/orientation_estimation_active", orientation_estimation_active);
    ddr_->registerVariable<int>("orientation_estimation_active", orientation_estimation_active,
                                boost::bind(&Rokubimini::orientationEstimationActiveCb, this, _1),
                                "Orientation Estimation Active", 0, 3);

    setSensorConfiguration(configuration_.getSensorConfiguration());
  }
  if (configuration_.hasForceTorqueOffset())
  {
    auto Fx = configuration_.getForceTorqueOffset()(0, 0);
    nh.setParam("force_torque_offset/Fx", Fx);
    ddr_->registerVariable<double>("Fx", Fx, boost::bind(&Rokubimini::forceTorqueOffsetFxCb, this, _1),
                                   "Force Offset x");
    auto Fy = configuration_.getForceTorqueOffset()(1, 0);
    nh.setParam("force_torque_offset/Fy", Fy);
    ddr_->registerVariable<double>("Fy", Fy, boost::bind(&Rokubimini::forceTorqueOffsetFyCb, this, _1),
                                   "Force Offset y");
    auto Fz = configuration_.getForceTorqueOffset()(2, 0);
    nh.setParam("force_torque_offset/Fz", Fz);
    ddr_->registerVariable<double>("Fz", Fz, boost::bind(&Rokubimini::forceTorqueOffsetFzCb, this, _1),
                                   "Force Offset z");
    auto Tx = configuration_.getForceTorqueOffset()(3, 0);
    nh.setParam("force_torque_offset/Tx", Tx);
    ddr_->registerVariable<double>("Tx", Tx, boost::bind(&Rokubimini::forceTorqueOffsetTxCb, this, _1),
                                   "Torque Offset x");
    auto Ty = configuration_.getForceTorqueOffset()(4, 0);
    nh.setParam("force_torque_offset/Ty", Ty);
    ddr_->registerVariable<double>("Ty", Ty, boost::bind(&Rokubimini::forceTorqueOffsetTyCb, this, _1),
                                   "Torque Offset y");
    auto Tz = configuration_.getForceTorqueOffset()(5, 0);
    nh.setParam("force_torque_offset/Tz", Tz);
    ddr_->registerVariable<double>("Tz", Tz, boost::bind(&Rokubimini::forceTorqueOffsetTzCb, this, _1),
                                   "Torque Offset z");

    setForceTorqueOffset(configuration_.getForceTorqueOffset());
  }
  auto use_custom_calibration = configuration_.getUseCustomCalibration();
  nh.setParam("use_custom_calibration", use_custom_calibration);
  ddr_->registerVariable<bool>("use_custom_calibration", use_custom_calibration,
                               boost::bind(&Rokubimini::useCustomCalibrationCb, this, _1), "Use custom calibration");
  if (configuration_.getUseCustomCalibration() && configuration_.hasSensorCalibration())
  {
    double variable;
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(0, 0);
    nh.setParam("sensor_calibration/calibration_matrix/1_1", variable);
    ddr_->registerVariable<double>("calibration_matrix/1_1", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_11Cb, this, _1), "Calibration matrix 1_1");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(0, 1);
    nh.setParam("sensor_calibration/calibration_matrix/1_2", variable);
    ddr_->registerVariable<double>("calibration_matrix/1_2", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_12Cb, this, _1), "Calibration matrix 1_2");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(0, 2);
    nh.setParam("sensor_calibration/calibration_matrix/1_3", variable);
    ddr_->registerVariable<double>("calibration_matrix/1_3", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_13Cb, this, _1), "Calibration matrix 1_3");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(0, 3);
    nh.setParam("sensor_calibration/calibration_matrix/1_4", variable);
    ddr_->registerVariable<double>("calibration_matrix/1_4", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_14Cb, this, _1), "Calibration matrix 1_4");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(0, 4);
    nh.setParam("sensor_calibration/calibration_matrix/1_5", variable);
    ddr_->registerVariable<double>("calibration_matrix/1_5", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_15Cb, this, _1), "Calibration matrix 1_5");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(0, 5);
    nh.setParam("sensor_calibration/calibration_matrix/1_6", variable);
    ddr_->registerVariable<double>("calibration_matrix/1_6", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_16Cb, this, _1), "Calibration matrix 1_6");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(1, 0);
    nh.setParam("sensor_calibration/calibration_matrix/2_1", variable);
    ddr_->registerVariable<double>("calibration_matrix/2_1", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_21Cb, this, _1), "Calibration matrix 2_1");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(1, 1);
    nh.setParam("sensor_calibration/calibration_matrix/2_2", variable);
    ddr_->registerVariable<double>("calibration_matrix/2_2", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_22Cb, this, _1), "Calibration matrix 2_2");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(1, 2);
    nh.setParam("sensor_calibration/calibration_matrix/2_3", variable);
    ddr_->registerVariable<double>("calibration_matrix/2_3", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_23Cb, this, _1), "Calibration matrix 2_3");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(1, 3);
    nh.setParam("sensor_calibration/calibration_matrix/2_4", variable);
    ddr_->registerVariable<double>("calibration_matrix/2_4", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_24Cb, this, _1), "Calibration matrix 2_4");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(1, 4);
    nh.setParam("sensor_calibration/calibration_matrix/2_5", variable);
    ddr_->registerVariable<double>("calibration_matrix/2_5", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_25Cb, this, _1), "Calibration matrix 2_5");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(1, 5);
    nh.setParam("sensor_calibration/calibration_matrix/2_6", variable);
    ddr_->registerVariable<double>("calibration_matrix/2_6", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_26Cb, this, _1), "Calibration matrix 2_6");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(2, 0);
    nh.setParam("sensor_calibration/calibration_matrix/3_1", variable);
    ddr_->registerVariable<double>("calibration_matrix/3_1", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_31Cb, this, _1), "Calibration matrix 3_1");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(2, 1);
    nh.setParam("sensor_calibration/calibration_matrix/3_2", variable);
    ddr_->registerVariable<double>("calibration_matrix/3_2", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_32Cb, this, _1), "Calibration matrix 3_2");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(2, 2);
    nh.setParam("sensor_calibration/calibration_matrix/3_3", variable);
    ddr_->registerVariable<double>("calibration_matrix/3_3", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_33Cb, this, _1), "Calibration matrix 3_3");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(2, 3);
    nh.setParam("sensor_calibration/calibration_matrix/3_4", variable);
    ddr_->registerVariable<double>("calibration_matrix/3_4", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_34Cb, this, _1), "Calibration matrix 3_4");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(2, 4);
    nh.setParam("sensor_calibration/calibration_matrix/3_5", variable);
    ddr_->registerVariable<double>("calibration_matrix/3_5", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_35Cb, this, _1), "Calibration matrix 3_5");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(2, 5);
    nh.setParam("sensor_calibration/calibration_matrix/3_6", variable);
    ddr_->registerVariable<double>("calibration_matrix/3_6", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_36Cb, this, _1), "Calibration matrix 3_6");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(3, 0);
    nh.setParam("sensor_calibration/calibration_matrix/4_1", variable);
    ddr_->registerVariable<double>("calibration_matrix/4_1", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_41Cb, this, _1), "Calibration matrix 4_1");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(3, 1);
    nh.setParam("sensor_calibration/calibration_matrix/4_2", variable);
    ddr_->registerVariable<double>("calibration_matrix/4_2", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_42Cb, this, _1), "Calibration matrix 4_2");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(3, 2);
    nh.setParam("sensor_calibration/calibration_matrix/4_3", variable);
    ddr_->registerVariable<double>("calibration_matrix/4_3", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_43Cb, this, _1), "Calibration matrix 4_3");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(3, 3);
    nh.setParam("sensor_calibration/calibration_matrix/4_4", variable);
    ddr_->registerVariable<double>("calibration_matrix/4_4", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_44Cb, this, _1), "Calibration matrix 4_4");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(3, 4);
    nh.setParam("sensor_calibration/calibration_matrix/4_5", variable);
    ddr_->registerVariable<double>("calibration_matrix/4_5", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_45Cb, this, _1), "Calibration matrix 4_5");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(3, 5);
    nh.setParam("sensor_calibration/calibration_matrix/4_6", variable);
    ddr_->registerVariable<double>("calibration_matrix/4_6", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_46Cb, this, _1), "Calibration matrix 4_6");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(4, 0);
    nh.setParam("sensor_calibration/calibration_matrix/5_1", variable);
    ddr_->registerVariable<double>("calibration_matrix/5_1", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_51Cb, this, _1), "Calibration matrix 5_1");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(4, 1);
    nh.setParam("sensor_calibration/calibration_matrix/5_2", variable);
    ddr_->registerVariable<double>("calibration_matrix/5_2", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_52Cb, this, _1), "Calibration matrix 5_2");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(4, 2);
    nh.setParam("sensor_calibration/calibration_matrix/5_3", variable);
    ddr_->registerVariable<double>("calibration_matrix/5_3", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_53Cb, this, _1), "Calibration matrix 5_3");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(4, 3);
    nh.setParam("sensor_calibration/calibration_matrix/5_4", variable);
    ddr_->registerVariable<double>("calibration_matrix/5_4", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_54Cb, this, _1), "Calibration matrix 5_4");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(4, 4);
    nh.setParam("sensor_calibration/calibration_matrix/5_5", variable);
    ddr_->registerVariable<double>("calibration_matrix/5_5", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_55Cb, this, _1), "Calibration matrix 5_5");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(4, 5);
    nh.setParam("sensor_calibration/calibration_matrix/5_6", variable);
    ddr_->registerVariable<double>("calibration_matrix/5_6", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_56Cb, this, _1), "Calibration matrix 5_6");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(5, 0);
    nh.setParam("sensor_calibration/calibration_matrix/6_1", variable);
    ddr_->registerVariable<double>("calibration_matrix/6_1", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_61Cb, this, _1), "Calibration matrix 6_1");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(5, 1);
    nh.setParam("sensor_calibration/calibration_matrix/6_2", variable);
    ddr_->registerVariable<double>("calibration_matrix/6_2", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_62Cb, this, _1), "Calibration matrix 6_2");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(5, 2);
    nh.setParam("sensor_calibration/calibration_matrix/6_3", variable);
    ddr_->registerVariable<double>("calibration_matrix/6_3", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_63Cb, this, _1), "Calibration matrix 6_3");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(5, 3);
    nh.setParam("sensor_calibration/calibration_matrix/6_4", variable);
    ddr_->registerVariable<double>("calibration_matrix/6_4", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_64Cb, this, _1), "Calibration matrix 6_4");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(5, 4);
    nh.setParam("sensor_calibration/calibration_matrix/6_5", variable);
    ddr_->registerVariable<double>("calibration_matrix/6_5", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_65Cb, this, _1), "Calibration matrix 6_5");
    variable = configuration_.getSensorCalibration().getCalibrationMatrix()(5, 5);
    nh.setParam("sensor_calibration/calibration_matrix/6_6", variable);
    ddr_->registerVariable<double>("calibration_matrix/6_6", variable,
                                   boost::bind(&Rokubimini::CalibrationMatrix_66Cb, this, _1), "Calibration matrix 6_6");
    setSensorCalibration(configuration_.getSensorCalibration());
  }
  if (configuration_.hasSaveConfiguration())
  {
    if (configuration_.getSaveConfiguration())
    {
      saveConfigParameter();
    }
  }
  ddr_->publishServicesTopics();
}
void Rokubimini::sincFilterSizeCb(int newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto force_torque_filter = configuration_.getForceTorqueFilter();
  force_torque_filter.setSincFilterSize(newValue);
  configuration_.setForceTorqueFilter(force_torque_filter);
}

void Rokubimini::chopEnableCb(bool newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto force_torque_filter = configuration_.getForceTorqueFilter();
  force_torque_filter.setChopEnable(newValue);
  configuration_.setForceTorqueFilter(force_torque_filter);
}

void Rokubimini::skipEnableCb(bool newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto force_torque_filter = configuration_.getForceTorqueFilter();
  force_torque_filter.setSkipEnable(newValue);
  configuration_.setForceTorqueFilter(force_torque_filter);
}

void Rokubimini::fastEnableCb(bool newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto force_torque_filter = configuration_.getForceTorqueFilter();
  force_torque_filter.setFastEnable(newValue);
  configuration_.setForceTorqueFilter(force_torque_filter);
}

void Rokubimini::imuAccelerationFilterCb(int newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  configuration_.setImuAccelerationFilter(static_cast<unsigned int>(newValue));
}

void Rokubimini::imuAngularRateFilterCb(int newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  configuration_.setImuAngularRateFilter(static_cast<unsigned int>(newValue));
}

void Rokubimini::imuAccelerationRangeCb(int newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  configuration_.setImuAccelerationRange(static_cast<unsigned int>(newValue));
}

void Rokubimini::imuAngularRateRangeCb(int newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  configuration_.setImuAngularRateRange(static_cast<unsigned int>(newValue));
}

void Rokubimini::calibrationMatrixActiveCb(bool newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_configuration = configuration_.getSensorConfiguration();
  sensor_configuration.setCalibrationMatrixActive(newValue);
  configuration_.setSensorConfiguration(sensor_configuration);
}

void Rokubimini::temperatureCompensationActiveCb(bool newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_configuration = configuration_.getSensorConfiguration();
  sensor_configuration.setTemperatureCompensationActive(newValue);
  configuration_.setSensorConfiguration(sensor_configuration);
}

void Rokubimini::imuActiveCb(int newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_configuration = configuration_.getSensorConfiguration();
  sensor_configuration.setImuActive(newValue);
  configuration_.setSensorConfiguration(sensor_configuration);
}

void Rokubimini::coordinateSystemConfigurationActiveCb(bool newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_configuration = configuration_.getSensorConfiguration();
  sensor_configuration.setCoordinateSystemConfigurationActive(newValue);
  configuration_.setSensorConfiguration(sensor_configuration);
}
void Rokubimini::inertiaCompensationActiveCb(int newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_configuration = configuration_.getSensorConfiguration();
  sensor_configuration.setInertiaCompensationActive(newValue);
  configuration_.setSensorConfiguration(sensor_configuration);
}
void Rokubimini::orientationEstimationActiveCb(int newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_configuration = configuration_.getSensorConfiguration();
  sensor_configuration.setOrientationEstimationActive(newValue);
  configuration_.setSensorConfiguration(sensor_configuration);
}
void Rokubimini::forceTorqueOffsetFxCb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto force_torque_offset = configuration_.getForceTorqueOffset();
  force_torque_offset(0,0) = newValue;
  configuration_.setForceTorqueOffset(force_torque_offset);
}

void Rokubimini::forceTorqueOffsetFyCb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto force_torque_offset = configuration_.getForceTorqueOffset();
  force_torque_offset(1,0) = newValue;
  configuration_.setForceTorqueOffset(force_torque_offset);
}

void Rokubimini::forceTorqueOffsetFzCb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto force_torque_offset = configuration_.getForceTorqueOffset();
  force_torque_offset(2,0) = newValue;
  configuration_.setForceTorqueOffset(force_torque_offset);
}

void Rokubimini::forceTorqueOffsetTxCb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto force_torque_offset = configuration_.getForceTorqueOffset();
  force_torque_offset(3,0) = newValue;
  configuration_.setForceTorqueOffset(force_torque_offset);
}

void Rokubimini::forceTorqueOffsetTyCb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto force_torque_offset = configuration_.getForceTorqueOffset();
  force_torque_offset(4,0) = newValue;
  configuration_.setForceTorqueOffset(force_torque_offset);
}

void Rokubimini::forceTorqueOffsetTzCb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto force_torque_offset = configuration_.getForceTorqueOffset();
  force_torque_offset(5,0) = newValue;
  configuration_.setForceTorqueOffset(force_torque_offset);
}

void Rokubimini::useCustomCalibrationCb(bool newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  configuration_.setUseCustomCalibration(newValue);
}

void Rokubimini::CalibrationMatrix_11Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(0, 0) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_12Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(0, 1) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_13Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(0, 2) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_14Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(0, 3) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_15Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(0, 4) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_16Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(0, 5) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_21Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(1, 0) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_22Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(1, 1) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_23Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(1, 2) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_24Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(1, 3) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_25Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(1, 4) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_26Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(1, 5) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_31Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(2, 0) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_32Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(2, 1) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_33Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(2, 2) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}
void Rokubimini::CalibrationMatrix_34Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(2, 3) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}
void Rokubimini::CalibrationMatrix_35Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(2, 4) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}
void Rokubimini::CalibrationMatrix_36Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(2, 5) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}
void Rokubimini::CalibrationMatrix_41Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(3, 0) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}
void Rokubimini::CalibrationMatrix_42Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(3, 1) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}
void Rokubimini::CalibrationMatrix_43Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(3, 2) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}
void Rokubimini::CalibrationMatrix_44Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(3, 3) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}
void Rokubimini::CalibrationMatrix_45Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(3, 4) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}
void Rokubimini::CalibrationMatrix_46Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(3, 5) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}
void Rokubimini::CalibrationMatrix_51Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(4, 0) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_52Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(4, 1) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_53Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(4, 2) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_54Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(4, 3) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_55Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(4, 4) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_56Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(4, 5) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_61Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(5, 0) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_62Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(5, 1) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_63Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(5, 2) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_64Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(5, 3) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_65Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(5, 4) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

void Rokubimini::CalibrationMatrix_66Cb(double newValue)
{
  ROS_INFO("Param modified: %d", newValue);
  auto sensor_calibration = configuration_.getSensorCalibration();
  auto calibration_matrix = sensor_calibration.getCalibrationMatrix();
  calibration_matrix(5, 5) = newValue;
  sensor_calibration.setCalibrationMatrix(calibration_matrix);
  configuration_.setSensorCalibration(sensor_calibration);
}

}  // namespace rokubimini