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
from geometry_msgs.msg import PointStamped

# 3.定义节点类
class TFPointBroadcasterPy(Node):
    def __init__(self):
        super().__init__("tf_point_broadcaster_py_node_py")
        self.point_pub=self.create_publisher(PointStamped,"point",10)
        self.x=0.2
        self.y=0.0
        self.z=0.0
        self.timer=self.create_timer(1.0,self.on_timer)

    def on_timer(self):
        ps=PointStamped()
        ps.header.stamp=self.get_clock().now().to_msg()
        ps.header.frame_id="laser"
        self.x+=0.05
        ps.point.x=self.x
        ps.point.y=self.y
        ps.point.z=self.z
        self.point_pub.publish(ps)


def main():
    # 2.初始化 ROS2 客户端
    rclpy.init()
    # 4.调用spin函数,并传入节点对象
    rclpy.spin(TFPointBroadcasterPy())
    # 5.释放资源
    rclpy.shutdown()

if __name__ == '__main__':
    main()