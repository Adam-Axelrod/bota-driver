import os
import sys
import pytest
import unittest

import launch
import launch_ros.actions
from ament_index_python import get_package_share_directory
import launch_testing.actions
import launch_testing.markers

@pytest.mark.launch_test
@launch_testing.markers.keep_alive
def generate_test_description():
    ld = launch.LaunchDescription([
        # launch_ros.actions.Node(
        #     package='rokubimini_serial',
        #     executable='rokubimini_serial_bus_manager_node',
        #     name='bus0',
        #     output='screen',
        #     on_exit=launch.actions.Shutdown(),
        #     parameters=[
        #         {
        #             'num_spinners': '1'
        #         },
        #         {
        #             'port': '/dev/ttyUSB0'
        #         },
        #         {
        #             'rokubiminis/ft_sensor0/name': 'ft_sensor0'
        #         },
        #         {
        #             'rokubiminis/ft_sensor0/product_name': 'BFT-SEN-11-02-03'
        #         }
        #     ]
        # ),
      launch.actions.DeclareLaunchArgument(
        name='ft_sensor_a_name',
        default_value='ft_sensor0'
      ),
      launch_ros.actions.Node(
        package='rokubimini_ethercat',
        executable='rokubimini_ethercat_bus_manager_node',
        name='bus0',
        output='screen',
        on_exit=launch.actions.Shutdown(),
        parameters=[
          os.path.join(get_package_share_directory('rokubimini'), 'config', 'rokubimini_sensor.yaml'),
          {
            'num_spinners': 2
          },
          {
            'time_step': 0.01
          },
          {
            'ethercat_bus': 'enp0s31f6'
          },
          {
            'rokubiminis': ['ft_sensor0']  # ['ft_sensor0', 'ft_sensor1']
          },
          {
            'rokubiminis/ft_sensor0/name': launch.substitutions.LaunchConfiguration('ft_sensor_a_name')
          },
          {
            'rokubiminis/ft_sensor0/product_name': 'BFT-ROKS-ECAT-M8'
          },
          {
            'rokubiminis/ft_sensor0/ethercat_address': 1
          }
        ]
      ),
        # launch_ros.actions.Node(
        #     package='rokubimini_ethercat',
        #     executable='rokubimini_ethercat_bus_manager_node',
        #     name='bus1',
        #     output='screen',
        #     on_exit=launch.actions.Shutdown(),
        #     parameters=[
        #         {
        #             'num_spinners': '1'
        #         },
        #         {
        #             'ethercat_bus': 'enx3c8cf8fb1b86'
        #         },
        #         {
        #             'rokubiminis/ft_sensor1/name': 'ft_sensor1'
        #         },
        #         {
        #             'rokubiminis/ft_sensor1/product_name': 'BFT-ROKS-ECAT-M8'
        #         },
        #         {
        #             'rokubiminis/ft_sensor1/ethercat_address': '1'
        #         }
        #     ]
        # )
      launch_testing.actions.ReadyToTest()
    ])
    return ld

# This is our test fixture. Each method is a test case.
# These run alongside the processes specified in generate_test_description()
# class TestBootProcess(unittest.TestCase):

  # def test_read_stdout(self, proc_output):
  #   """Check if 'asdf' was found in the stdout."""
  #   # 'proc_output' is an object added automatically by the launch_testing framework.
  #   # It captures the outputs of the processes launched in generate_test_description()
  #   # Refer to the documentation for further details.
  #   proc_output.assertWaitFor('asdf', timeout=10, stream='stdout')

@launch_testing.post_shutdown_test()
class TestProcessOutput(unittest.TestCase):

  def test_exit_codes(self, proc_info):
    """Check if the processes exited normally."""
    launch_testing.asserts.assertExitCodes(proc_info)
