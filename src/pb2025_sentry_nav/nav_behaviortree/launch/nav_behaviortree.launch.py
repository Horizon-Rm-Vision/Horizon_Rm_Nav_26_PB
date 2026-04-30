from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    pkg_share = get_package_share_directory('nav_behaviortree')
    param_file = os.path.join(pkg_share, 'config', 'nav_behaviortree.yaml')
    
    # 行为树节点
    behaviortree_nav_node = Node(
        package='nav_behaviortree',
        executable='nav_behaviortree',
        name='behaviortree_nav',
        output='screen',
        parameters=[param_file]
    )
    
    # 创建launch描述
    ld = LaunchDescription()
    
    # 添加动作到launch描述
    ld.add_action(behaviortree_nav_node)
    
    return ld
