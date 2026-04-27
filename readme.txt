/*以下是作出修改的部分
雷达ip末两位为09
建图命令需使用*/
ros2 launch pb2025_nav_bringup rm_navigation_reality_launch.py \
slam:=True \
use_robot_state_pub:=True
/*保存地图的命令*/
ros2 run nav2_map_server map_saver_cli -f <YOUR_MAP_NAME>
/*原名令后加上了车型，但在agx上无法运行遂修改，YOUR_MAP_NAME处修改为scan可以运行其他不可，目前为找到原因*/
/*导航命令运行之前需将自己建好的图和pcd文件移动至相应文件夹内即pb2025_nav_bringup*/
ros2 launch pb2025_nav_bringup rm_navigation_reality_launch.py \
world:=<YOUR_WORLD_NAME> \
slam:=False \
use_robot_state_pub:=True
2025.9.28重定位测试小范围内可用大范围等待登陆实车测验
解决以上问题的方法为colcon build --symlink-install --cmake-args -DCMAKE_BUILD_TYPE=Release --parallel-workers 1

