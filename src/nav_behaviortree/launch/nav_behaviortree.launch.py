from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
import os

def generate_launch_description():
    # 声明launch参数
    declare_tree_xml_file = DeclareLaunchArgument(
        'tree_xml_file',
        default_value='/home/horizon/ros_ws6/src/nav_behaviortree/tree/nav.xml',
        description='Full path to behavior tree xml file')
    
    # 行为树节点
    behaviortree_nav_node = Node(
        package='nav_behaviortree',
        executable='nav_behaviortree',
        name='behaviortree_nav',
        output='screen',
        parameters=[{
            'tree_xml_file': LaunchConfiguration('tree_xml_file')
        }]
    )
    
    # 创建launch描述
    ld = LaunchDescription()
    
    # 添加动作到launch描述
    ld.add_action(declare_tree_xml_file)
    ld.add_action(behaviortree_nav_node)
    
    return ld
