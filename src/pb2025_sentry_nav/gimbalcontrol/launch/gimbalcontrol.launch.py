from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(
            package="gimbalcontrol",
            executable="gimbalcontrol",
            name="gimbalcontrol",
            output="screen",
        )
    ])
