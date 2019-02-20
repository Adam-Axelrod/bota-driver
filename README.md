# Rokubi mini 2.0 - Force-Torque Sensor

## Overview

This software package will provide a driver and a ROS interface for the ethercat version of the rokubi mini force-torque sensor.
This is at the moment just a skeleton to connect to an ethercat slave and support the driver development of it sfirmware. 

**Authors(s):** Marco Pagnamenta, Markus Staeuble

## Building

[![Build Status](https://ci.leggedrobotics.com/buildStatus/icon?job=bitbucket_leggedrobotics/rokubimini_ethercat_sdk/master)](https://ci.leggedrobotics.com/job/bitbucket_leggedrobotics/job/rokubimini_ethercat_sdk/job/master/)

## Installation

### Building from Source

#### Dependencies

- [Robot Operating System (ROS)](http://wiki.ros.org) (middleware for robotics),
- [any_common](https://bitbucket.org/leggedrobotics/any_common)
- [cosmo](https://bitbucket.org/leggedrobotics/cosmo)
- [message_logger](https://bitbucket.org/leggedrobotics/message_logger)
- [kindr_ros](https://github.com/ethz-asl/kindr_ros)
- [kindr](https://github.com/ethz-asl/kindr)
- [openethercat_soem](https://bitbucket.org/leggedrobotics/openethercat_soem)
- [soem_interface](https://bitbucket.org/leggedrobotics/soem_interface)

#### Building

To build the cosmo node from source, clone the latest version from this repository into your catkin workspace and compile the package using

	cd catkin_workspace/src
	git clone https://bitbucket.org/leggedrobotics/rokubimini_ethercat_sdk
	cd ../
	catkin build rokubimini_ethercat_cosmo

### Unit Tests

No unit tests so far.


## Usage

You need to have sudo rights to the network card. Use the provided setcap launch files to achieve this

  roslaunch rokubimini_ethercat_cosmo  rokubimini_ethercat_setcap.launch password:=<your_sudo_password>

## Nodes

### rokubimini_cosmo


#### Subscribed Topics

None

#### Published Topics

* **`/topic_name`** ([rokubimini_msgs/Reading])

	All possible sensor readings. Values are calibrated if the parameter to use the calibration is enabled. topic_name shall can be set in the publishers.yaml file

#### Parameters