"""
需求：
步骤:
    1.导包
    2.初始化 ROS2 客户端
    3.定义节点类
    
    4.调用spin函数,并传入节点对象
    5.释放资源
"""

# 1.导包
import rclpy
from rclpy.node import Node
import sys
from rclpy.logging import get_logger
from tf2_ros.static_transform_broadcaster import StaticTransformBroadcaster
from geometry_msgs.msg import TransformStamped
import tf_transformations

# 3.定义节点类
class TFStaticBroadcasterPy(Node):
    def __init__(self,argv):
        super().__init__("tf_static_broadcaster_py_node_py")
        self.broadcaster=StaticTransformBroadcaster(self)
        self.pub_static_tf(argv)

    def pub_static_tf(self,argv):
        ts=TransformStamped()
        ts.header.stamp=self.get_clock().now().to_msg()
        ts.header.frame_id=argv[7]
        ts.child_frame_id=argv[8]

        ts.transform.translation.x=float(argv[1])
        ts.transform.translation.y=float(argv[2])
        ts.transform.translation.z=float(argv[3])

        qtn=tf_transformations.quaternion_from_euler(
            float(argv[4]),
            float(argv[5]),
            float(argv[6])
        )
        ts.transform.rotation.x=qtn[0]
        ts.transform.rotation.y=qtn[1]
        ts.transform.rotation.z=qtn[2]
        ts.transform.rotation.w=qtn[3]

        self.broadcaster.sendTransform(ts)



def main():
    if len(sys.argv) !=9:
        get_logger("rclpy").error("传入的参数不合法！")
        return
    # 2.初始化 ROS2 客户端
    rclpy.init()
    # 4.调用spin函数,并传入节点对象
    rclpy.spin(TFStaticBroadcasterPy())
    # 5.释放资源
    rclpy.shutdown()

if __name__ == '__main__':
    main()