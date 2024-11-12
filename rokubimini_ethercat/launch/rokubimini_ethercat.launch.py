import os
import sys

from ament_index_python.packages import get_package_share_directory
import launch
import launch_ros.actions
import yaml

from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration

def generate_launch_description():

    config_file_arg = DeclareLaunchArgument(
        'config_file',
        default_value = os.path.join(get_package_share_directory('rokubimini'), 'config', 'rokubimini_sensor.yaml'),
        description='Configuration file'
    )

    print(os.path.join(get_package_share_directory('rokubimini'), 'config', 'rokubimini_sensor.yaml'))

    node = launch_ros.actions.Node(
            package='rokubimini_ethercat',
            executable='rokubimini_ethercat_bus_manager_node',
            name='bus0',
            output='screen',
            on_exit=launch.actions.Shutdown(),
            parameters=[
                LaunchConfiguration('config_file'),
                {
                    'num_spinners': 2
                },
                # {
                #     'time_step': 0.01
                # },
                {
                    'ethercat_bus': 'enp0s31f6'
                },
                {
                    'rokubiminis': ['ft_sensor0']  
                },
                {
                    'rokubiminis/ft_sensor0/name': 'ft_sensor0',
                    'rokubiminis/ft_sensor0/product_name': 'BFT-ROKA-ECAT-M8',
                    'rokubiminis/ft_sensor0/ethercat_address': 1
                },
            ]
        )

    return launch.LaunchDescription([
        config_file_arg,
        node,
    ])
 



if __name__ == '__main__':
    generate_launch_description()
