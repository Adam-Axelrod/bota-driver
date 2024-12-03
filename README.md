# Rokubi mini 2.0 - Force-Torque Sensor - README

## This is the development branch for ROS2. This branch is still under development! Expect profound changes in the code.

### Notes

Compatible with **ROS Iron Irwini** and **ROS Jazzy Jalisco**.

The dependencies for ethercat grant is removed until it is migrated to ROS2. For now run the EtherCAT device driver as `root`.

### Dependencies for ROS2

- [soem for ROS2](https://github.com/cplasberg/soem/tree/foxy-devel)
  - We provide a stable fork of the SOEM package along with our repository.

Helpful script to migrate your launch files to ROS2

- [launch_file_migrator](https://github.com/aws-robotics/ros2-launch-file-migrator)

## Overview

This software package will provide a driver and a ROS interface for the ethercat and serial version of the rokubi mini force-torque sensor.
This is at the moment just a skeleton to connect to rokubi mini devices and support the driver development of its firmware.

**Authors(s):** Ilias Patsiaouras, Martin Wermelinger, Mike Karamousadakis

## Building

[![pipeline status](https://gitlab.com/botasys/bota_driver/badges/master/pipeline.svg)](https://gitlab.com/botasys/bota_driver/-/commits/iron-devel)

## Installation

### Building from Source

In order to use the `bota_driver` package, you need to download first the following dependencies:

#### Dependencies

- [Robot Operating System (ROS)](http://wiki.ros.org) (middleware for robotics),
<!-- - [soem for ROS2](https://github.com/cplasberg/soem/tree/foxy-devel) -->
- [xacro for ROS2](https://github.com/ros/xacro/tree/ros2)

Before building, you need to clone the repository and make sure that all the binary dependencies are installed. To do so, run in a terminal:

```bash
cd ros2_workspace/ && rosdep update && rosdep install --from-path src --ignore-src -y -r
```

#### Building

To build the bota_driver from source, clone the latest version from this repository into your ros2 workspace and compile the package using:

The `colcon` command line tool:

  ```bash
  cd ros2_workspace/src
  git clone https://gitlab.com/botasys/bota_driver.git
  cd bota_driver
  git checkout iron-devel
  cd ../../
  colcon build --symlink-install --packages-up-to bota_driver
  ```

### Unit Tests

No unit tests so far.


## Packages

#### `rokubimini`
* The core C++ library to interface one or multiple rokubimini devices. Contains abstract interfaces to start the communication.

#### `rokubimini_ethercat`
* The EtherCAT implementation of rokubimini.

#### `rokubimini_serial`
* The Serial implementation of rokubimini.

#### `rokubimini_bus_manager`
* An abstract class for managing a bus.

#### `bota_node`
* ROS node wrapper with some convenience functions using `bota_worker`.

#### `bota_worker`
* High resolution and threaded version of the ROS rate class.

#### `bota_signal_handler`
* Contains a static signal handling helper class.

#### `rokubimini_msgs`
* Contains the definitions of the ROS messages and services used for communication over ROS.

## Usage

### Launching

**Note:** The driver node sets the realtime priority to ensure the correct update rate with low jitter. Therefore your user needs rights to set this priority. If you are running the launch file as a **normal** user, you need to append to your `/etc/security/limits.conf` file the following lines (change `username` to your username):
```bash
username		 soft	 rtprio	  99
username		 hard	 rtprio	  99
```
Please log off and log in again for the changes to take effect!

#### Serial

If no EtherCAT device is present, the `ros2 launch` commands with only serial devices works without `root` privileges provided that the user is in the `dialout` group. This can be done with:

```bash
sudo usermod -a -G dialout username
```
Please log off and log in again for the changes to take effect!

To run the sensor you can use the following command:
```bash
ros2 launch rokubimini_serial rokubimini_serial.launch.py
```

##### EtherCAT
To run an EtherCAT sensor the following command to run the device driver has to be combined with escalated privileges (e.g. `su root` or `sudo su`, if you don't have set a `root` password).
```bash
ros2 launch rokubimini_ethercat rokubimini_ethercat.launch.py
```

### Configuration

In order to run your existing setup, you should modify accordingly the launch file that matches your case (`serial` or `ethercat`  - found in `rokubimini_[serial|ethercat]/launch` directory). In these `launch` files, there are two kinds of parameters; parameters for each rokubimini and parameters for the bus.

The parameters for each rokubimini are the following:
- `name`: The name of the rokubimini devices. Needed to handle multiple devices on the master side,
- `configuration_file`: The relative path to the configuration file of the sensor
- `product_name`: The product name of each device.
- `ethercat_address` (**EtherCAT only**): The address of the EtherCAT device. EtherCAT addresses are distributed to each slave incrementally. The slave closest to the master has address 1, the second one 2 etc.

The parameters for each bus are the following:
- For the `ethercat` bus:
  - `ethercat_bus`: The ethercat bus containing the sensor. Is the ethernet adapter name on which the sensor is connected to, as indicated in the `ifconfig` command output.
- For the `serial` bus:
  - `port`: The serial port to connect to communicate with the serial sensor.
  - `baud_rate`: The baud rate used for the serial communication.

For configuring the sensor parameters, the following parameters can be set in a `rokubimini_sensor.yaml` file (and set in the `configuration_file` parameter of the `launch` file):

|Parameter|Possible Values|Remark|
|:--------|:-------------:|:-----|
|`set_reading_to_nan_on_disconnect`|`true`/`false`|Sets the reading to nan when the sensor disconnects|
|`imu_acceleration_range`|0|± 2g|
||1|± 4g|
||2|± 8g|
||3|± 16g|
|`imu_angular_rate_range`|0|± 250°/s|
||1|± 500°/s|
||2|± 1000°/s|
||3|± 2000°/s|
|`imu_acceleration_filter`|1|460Hz|
|(cut-off frequency)|2|184Hz|
||3|92Hz|
||4|41Hz|
||5|21Hz|
||6|10Hz|
||7|5Hz|
|`imu_angular_rate_filter`|3|184Hz|
|(cut-off frequency)|4|92Hz|
||5|41Hz|
||6|21Hz|
||7|10Hz|
||8|5Hz|
|`sensor_configuration/app_mode`|0|Calibration disabled|
||1|Calibration enabled - only forces published|
||2|Calibration enabled - forces and IMU published|
|`sensor_configuration/app_sub_mode`|See below*|See below*|
|`sensor_configuration/calibration_matrix_active`|`true`/`false`|Use the calibration matrix to compute sensor output|
|`sensor_configuration/temperature_compensation_active`|`true`/`false`|Compensate drift due to temperature !not supported yet!|
|`sensor_configuration/imu_active`|0|no IMU active|
||1|internal IMU active|
||2|external IMU active (if available)|
||3|both IMUs active|
|`sensor_configuration/coordinate_system_active`|`true`/`false`|Set a user defined coordinate system|
|`sensor_configuration/inertia_compensation_active`|`true`/`false`|Enables compensation due to inertia effect|
|`sensor_configuration/orientation_estimation_active`|`true`/`false`|Enables orientation estimation and outputs a quaternion|

The `sensor_configuration/app_sub_mode` parameter sets the cut-off frequency and the sampling rate of the sensor. The mapping of `app_sub_mode` to cut-off frequency and sampling rate is given below.

|App Sub-Mode|Cut-off Frequency|Sampling Rate|
|:----------:|----------------:|------------:|
|0|2.623 Hz|10 Hz|
|1|5.237 Hz|20 Hz|
|2|6.549 Hz|25 Hz|
|3|13.090 Hz|50 Hz|
|4|26.200 Hz|100 Hz|
|5|52.490 Hz|200 Hz|
|6|65.490 Hz|249.4 Hz|
|7|71.050 Hz|270.4 Hz|
|8|105.400 Hz|400 Hz|
|9|133.400 Hz|505.3 Hz|
|10|212.200 Hz|800 Hz|
|11|268.900 Hz|1011 Hz|
|12|430.000 Hz|1600 Hz|
|13|578.500 Hz|2133 Hz|
|14|882.800 Hz|3200 Hz|
|15|1070.000 Hz|3840 Hz|
|16|2.277 Hz|10 Hz|
|17|4.544 Hz|20 Hz|
|18|5.688 Hz|25 Hz|
|19|11.370 Hz|50 Hz|
|20|22.750 Hz|100 Hz|
|21|45.550 Hz|200 Hz|
|22|56.820 Hz|249.4 Hz|
|23|61.640 Hz|270.4 Hz|
|24|91.330 Hz|400 Hz|
|25|115.600 Hz|505.3 Hz|
|26|183.700 Hz|800 Hz|
|27|232.600 Hz|1011 Hz|
|28|370.900 Hz|1600 Hz|
|29|497.800 Hz|2133 Hz|
|30|756.300 Hz|3200 Hz|
|31|914.200 Hz|3840 Hz|

### Subscribed Topics

None

### Published Topics

* **`/<bus_name>/<rokubimini_name>/ft_sensor_readings/reading`** (`rokubimini_msgs/Reading`)
* **`/<bus_name>/<rokubimini_name>/ft_sensor_readings/imu`** ([`sensor_msgs/Imu`](http://docs.ros.org/melodic/api/sensor_msgs/html/msg/Imu.html))
* **`/<bus_name>/<rokubimini_name>/ft_sensor_readings/wrench`** ([`geometry_msgs/WrenchStamped`](http://docs.ros.org/melodic/api/geometry_msgs/html/msg/WrenchStamped.html))
* **`/<bus_name>/<rokubimini_name>/ft_sensor_readings/temperature`** ([`sensor_msgs/Temperature`](http://docs.ros.org/melodic/api/sensor_msgs/html/msg/Temperature.html))
* **`/diagnostics`** ([`diagnostic_msgs/DiagnosticArray`](http://docs.ros.org/en/melodic/api/diagnostic_msgs/html/msg/DiagnosticArray.html))

### Services

- For Serial devices:
  * **`/<bus_name>/<rokubimini_name>/firmware_update`** (`rokubimini_msgs/FirmwareUpdateSerial`). Arguments:
    * `file_path`: The path of the firmware update file.
  * **`/<bus_name>/<rokubimini_name>/reset_wrench`** (`rokubimini_msgs/ResetWrench`). Arguments:
    * `desired_wrench`: The desired wrench to set.
- For EtherCAT devices:
  * **`/<bus_name>/<rokubimini_name>/firmware_update`** (`rokubimini_msgs/FirmwareUpdateEthercat`). Arguments:
    * `file_name`: The name of the firmware file.
    * `file_path`: The path of the firmware update file.
	* `password`: The password for authorization.
  * **`/<bus_name>/<rokubimini_name>/reset_wrench`** (`rokubimini_msgs/ResetWrench`). Arguments:
    * `desired_wrench`: The desired wrench to set.

**Notes:**
- The **`<bus_name>`** is the `name` attribute in the `node` element, that is set in the launch file.
- The **`<rokubimini_name>`** is the configuration parameter `ft_sensor_x_name` that is set in the launch file.
## Support

For any queries or problems found with the software provided, please contact us at `support@botasys.com`
