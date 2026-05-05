import os
import yaml
import subprocess
import sys

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch_ros.descriptions import ParameterFile
from nav2_common.launch import RewrittenYaml

def generate_launch_description():
    bringup_dir = get_package_share_directory("pb2025_nav_bringup")
    odin_pkg_dir = get_package_share_directory("odin_ros_driver")
    odin_config_dir = os.path.join(odin_pkg_dir, "config")

    namespace = LaunchConfiguration("namespace")
    params_file = LaunchConfiguration("params_file")
    use_respawn = LaunchConfiguration("use_respawn")
    
    declare_namespace_cmd = DeclareLaunchArgument(
        "namespace",
        default_value="",
        description="Top-level namespace",
    )

    declare_params_file_cmd = DeclareLaunchArgument(
        "params_file",
        default_value=os.path.join(
            bringup_dir, "config", "reality", "nav2_params.yaml"
        ),
        description="Full path to the ROS2 parameters file to use for all launched nodes",
    )

    declare_odin_config_file_cmd = DeclareLaunchArgument(
        "config_file",
        default_value=os.path.join(odin_config_dir, "control_command.yaml"),
        description="Path to the odin control config YAML file",
    )

    declare_use_respawn_cmd = DeclareLaunchArgument(
        "use_respawn",
        default_value="False",
        description="Whether to respawn if a node crashes.",
    )

    configured_params = ParameterFile(
        RewrittenYaml(
            source_file=params_file,
            root_key=namespace,
            param_rewrites={},
            convert_types=True,
        ),
        allow_substs=True,
    )

    start_livox_ros_driver2_node = Node(
        package="livox_ros_driver2",
        executable="livox_ros_driver2_node",
        name="livox_ros_driver2",
        output="screen",
        namespace=namespace,
        respawn=use_respawn,
        respawn_delay=2.0,
        parameters=[configured_params],
    )

    # Detect actual connected devices by scanning USB
    try:
        result = subprocess.run(["lsusb"], capture_output=True, text=True, timeout=5)
        # Count devices matching Rockchip VID:PID (2207:0019 or 2207:001a)
        connected_devices = 0
        for line in result.stdout.split("\n"):
            if "2207:0019" in line or "2207:001a" in line:
                connected_devices += 1
    except Exception:
        connected_devices = 1  # Default to 1 if detection fails

    # Read num_devices at generation time (static value needed to create node list)
    num_devices = int(os.environ.get("NUM_DEVICES", str(connected_devices)))
    # Also allow override via launch arg
    try:
        for arg in sys.argv:
            if arg.startswith("num_devices:="):
                num_devices = int(arg.split(":=")[1])
    except Exception:
        pass
    # Use detected device count if not explicitly specified
    if num_devices == 1 and connected_devices > 1:
        num_devices = connected_devices

    print(
        f"[qd_launch.py] Detected {connected_devices} connected device(s), launching {num_devices} device node(s)"
    )

    # Load base config once
    base_config_path = os.path.join(odin_config_dir, "control_command.yaml")
    with open(base_config_path, "r") as config_file:
        base_params = yaml.safe_load(config_file)

    host_sdk_node = Node(
        package="odin_ros_driver",
        executable="host_sdk_sample",
        name="host_sdk_sample",
        output="screen",
        respawn=use_respawn,
        respawn_delay=2.0,
        parameters=[
            {"config_file": LaunchConfiguration("config_file")},
        ],
    )

    odin_nodes = [host_sdk_node]

    for i in range(num_devices):
        ns = "odin1_{}".format(i)  # e.g. odin1_0, odin1_1
        # Use cam-index based calib path (calib file is generated at runtime by host_sdk_sample)
        calib_path = os.path.join(odin_config_dir, "calib_cam{}.yaml".format(i))

        # --- pcd2depth node ---
        pcd2depth_params = dict(base_params)
        pcd2depth_params["calib_file_path"] = calib_path
        pcd2depth_params["cloud_raw_topic"] = "/{}/cloud_raw".format(ns)
        pcd2depth_params["color_raw_topic"] = "/{}/image".format(ns)
        pcd2depth_params["depth_image_topic"] = "/{}/depth_img_competetion".format(ns)
        pcd2depth_params["depth_cloud_topic"] = "/{}/depth_img_competetion_cloud".format(ns)
        odin_nodes.append(
            Node(
                package="odin_ros_driver",
                executable="pcd2depth_ros2_node",
                name="pcd2depth_ros2_node_{}".format(i),
                output="screen",
                respawn=use_respawn,
                respawn_delay=2.0,
                parameters=[
                    pcd2depth_params,
                ],
            )
        )

        # --- cloud reprojection node ---
        reproj_params = dict(base_params)
        reproj_params["calib_file_path"] = calib_path
        reproj_params["cloud_slam_topic"] = "/{}/cloud_slam".format(ns)
        reproj_params["odometry_topic"] = "/{}/odometry".format(ns)
        reproj_params["wiwc_topic"] = "/{}/wiwc".format(ns)
        reproj_params["reprojected_image_topic"] = "/{}/reprojected_image".format(ns)
        odin_nodes.append(
            Node(
                package="odin_ros_driver",
                executable="cloud_reprojection_ros2_node",
                name="cloud_reprojection_ros2_node_{}".format(i),
                output="screen",
                respawn=use_respawn,
                respawn_delay=2.0,
                parameters=[
                    reproj_params,
                ],
            )
        )

        # --- image overlay node ---
        overlay_params = dict(base_params)
        overlay_params["register_keys.overlay_reprojected_topic"] = "/{}/reprojected_image".format(ns)
        overlay_params["register_keys.overlay_camera_topic"] = "/{}/image/undistorted".format(ns)
        overlay_params["register_keys.overlay_output_topic"] = "/{}/overlay_image".format(ns)
        odin_nodes.append(
            Node(
                package="odin_ros_driver",
                executable="image_overlay_node",
                name="image_overlay_node_{}".format(i),
                output="screen",
                respawn=use_respawn,
                respawn_delay=2.0,
                parameters=[
                    overlay_params,
                ],
            )
        )

    ld = LaunchDescription()

    # Declare the launch options
    ld.add_action(declare_namespace_cmd)
    ld.add_action(declare_params_file_cmd)
    ld.add_action(declare_odin_config_file_cmd)
    ld.add_action(declare_use_respawn_cmd)

    # Launch Livox node
    ld.add_action(start_livox_ros_driver2_node)

    # Launch Odin nodes
    for node in odin_nodes:
        ld.add_action(node)

    # Launch merge_cloud node
    merge_cloud_config_file = os.path.join(
        get_package_share_directory('merge_cloud'), 'config', 'merge_cloud.yaml'
    )
    merge_cloud_node = Node(
        package='merge_cloud',
        executable='merge_cloud_node',
        name='merge_cloud_node',
        output='screen',
        parameters=[merge_cloud_config_file],
    )
    ld.add_action(merge_cloud_node)

    return ld
