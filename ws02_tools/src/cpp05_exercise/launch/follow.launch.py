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
# from ament_index_python.packages import get_package_share_directory

def generate_launch_description():

    # 启动turtlesim_node节点
    turtle=Node(package="turtlesim",executable="turtlesim_node")

    # 启动自定义的spawn节点
    spawn=Node(package="cpp05_exercise",executable="exer01_tf_spawn",parameters=[{"turtle_name":"t2"}])

    # 分别广播两只乌龟相对于world的坐标变换
    broadcaster1=Node(package="cpp05_exercise",executable="exer02_tf_broadcaster",name="broa1")
    broadcaster2=Node(package="cpp05_exercise",executable="exer02_tf_broadcaster",name="broa2",
                      parameters=[{"turtle":"t2"}])
    
    # 创建监听节点
    listener = Node(package="cpp05_exercise",executable="exer03_tf_listener",
                    parameters=[{"father_frame":"t2","child_frame":"turtle1"}])
    
    return LaunchDescription([turtle,spawn,broadcaster1,broadcaster2,listener])