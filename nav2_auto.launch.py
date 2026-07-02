from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    nav2_dir = get_package_share_directory("nav2_bringup")
    base = "/ws/src/myAGV_lab_project"
    return LaunchDescription([
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                os.path.join(nav2_dir, "launch", "bringup_launch.py")),
            launch_arguments={
                "map": os.path.join(base, "maps", "lab_map.yaml"),
                "use_sim_time": "false",
                "params_file": os.path.join(base, "config", "nav2_params.yaml"),
                "autostart": "true",
            }.items())])
