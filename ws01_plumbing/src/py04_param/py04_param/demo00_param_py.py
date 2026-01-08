"""
1.创建参数对象
2.解析参数
"""

# 1.导包
import rclpy
from rclpy.node import Node

# 3.定义节点类
class MyParam(Node):
    def __init__(self):
        super().__init__("my_param_node_py")
        self.get_logger().info("参数API使用(python)")
        # 1.创建参数对象
        p1=rclpy.Parameter("car_name",value="tiger")
        p2=rclpy.Parameter("width",value=1.5)
        p3=rclpy.Parameter("wheels",value=4)

        # 2.解析参数
        self.get_logger().info("car_name=%s"%p1.value)
        self.get_logger().info("width=%s"%p2.value)
        self.get_logger().info("wheels=%s"%p3.value)

        self.get_logger().info("key=%s"%p1.name)


def main():
    # 2.初始化 ROS2 客户端
    rclpy.init()
    # 4.调用spin函数,并传入节点对象
    rclpy.spin(MyParam())
    # 5.释放资源
    rclpy.shutdown()

if __name__ == '__main__':
    main()