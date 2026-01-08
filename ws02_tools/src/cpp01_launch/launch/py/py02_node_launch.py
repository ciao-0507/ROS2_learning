from launch import LaunchDescription
from launch_ros.actions import Node
# 封装终端指令相关类--------------
# from launch.actions import ExecuteProcess
# from launch.substitutions import FindExecutable
# 参数声明与获取-----------------
# from launch.actions import DeclareLaunchArgument
# from launch.substitutions import LaunchConfiguration
# 文件包含相关-------------------
# from launch.actions import IncludeLaunchDescription
# from launch.launch_description_sources import PythonLaunchDescriptionSource
# 分组相关----------------------
# from launch_ros.actions import PushRosNamespace
# from launch.actions import GroupAction
# 事件相关----------------------
# from launch.event_handlers import OnProcessStart, OnProcessExit
# from launch.actions import ExecuteProcess, RegisterEventHandler,LogInfo
# 获取功能包下share目录路径-------
from ament_index_python.packages import get_package_share_directory
import os

"""
    需求：演示 Node 的使用
     
    构造函数参数说明：
    - package 被执行的程序所属的功能包
    - executable 可执行程序
    - name 节点名称
    - namespace 设置命名空间
    - exec_name 设置程序标签
    - parameters 设置参数
    - remappings 实现话题重映射
    - ros_arguments 为节点传参
    - arguments 为节点传参
    - respawn 是否自动重启
"""

def generate_launch_description():
    # turtle1 = Node(
    #     package="turtlesim",
    #     executable="turtlesim_node",
    #     exec_name="my_label"
    # )
    turtle2 = Node(
        package="turtlesim",
        executable="turtlesim_node",
        name="haha",
        respawn=True,
        # 直接设置参数
        # parameters=[{"background_r": 255,"background_g": 0,"background_b": 0}]
        # 读取yaml文件(通过yaml文件的绝对路进读取)
        # parameters=["/home/ciao/ROS/ws02_tools/install/cpp01_launch/share/cpp01_launch/config/haha.yaml"]
        # 优化：动态获取路径
        parameters=[os.path.join(get_package_share_directory("cpp01_launch"),"config","haha.yaml")]
    )
    return LaunchDescription([turtle2])