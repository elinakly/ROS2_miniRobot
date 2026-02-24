from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package="mini_robot",
            executable="fake_sensor",
            name="fake_sensor"
        ),
        Node(
            package="mini_robot",
            executable="controller",
            name="controller"
        ),
    ])