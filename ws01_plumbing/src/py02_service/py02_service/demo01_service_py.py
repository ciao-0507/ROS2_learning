"""
需求:编写服务端,接收客户端发送的请求,提取其中两个整型数据,相加后将结果响应回客户端.
步骤:
    1.包含头文件;
    2.初始化 ROS2 节点
    3.定义节点类
        3-1.创建服务端
        3-2.回调函数:解析请求数据,并响应结果
    4.调用spin函数,并传入节点对象指针
    5.释放资源
"""

# 1.导包
import rclpy
from rclpy.node import Node
from base_interfaces_demo.srv import AddInts

# 3.定义节点类
class AddIntsService(Node):
    def __init__(self):
        super().__init__("add_ints_service_node_py")
        self.get_logger().info("服务端创建了！(python)")
        # 3-1.创建服务端
        self.server=self.create_service(AddInts,"add_ints",self.add)
    
    def add(self,request,response):
        # 3-2.回调函数:解析请求数据,并响应结果
        response.sum=request.num1+request.num2
        self.get_logger().info("%d+%d=%d"%(request.num1,request.num2,response.sum))
        return response

def main():
    # 2.初始化 ROS2 客户端
    rclpy.init()
    # 4.调用spin函数,并传入节点对象
    rclpy.spin(AddIntsService())
    # 5.释放资源
    rclpy.shutdown()

if __name__ == '__main__':
    main()