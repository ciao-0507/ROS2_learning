"""
需求:编写动作服务端,需要解析客户端提交的数字,遍历该数字并累加求和,将最终结果响应回
    客户端,且请求响应过程中需要生成连续反馈
流程:
    2.初始化ROS2客户端
    3.自定义节点类
        3-1.创建动作服务端对象
        3-2.处理提交的目标值(回调函数) --- 已有默认实现
        3-3.处理取消请求(回调函数) --- 已有默认实现
        3-4.生成连续反馈与最终响应(回调函数)
    4.调用spin函数
    5.资源释放
"""

# 1.导包
import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer,GoalResponse
from rclpy.action.server import ServerGoalHandle
from base_interfaces_demo.action import Progress
import time

# 3.定义节点类
class ProgressActionServer(Node):
    def __init__(self):
        super().__init__("progress_action_server_node_py")
        self.get_logger().info("动作通信服务端创建！")
        # 创建动作服务端对象
        # node: Any, action_type: Any, action_name: Any, execute_callback
        self.server=ActionServer(
            self,
            Progress,
            "get_sum",
            self.execute_callback,
            cancel_callback=self.cancel_callback
        )
    
    def cancel_callback(self,cancel_request):
        self.get_logger().info("客户端终止！")
        return GoalResponse.ACCEPT

    def execute_callback(self,goal_handle: ServerGoalHandle):
        # 1.生成连续反馈
        num=goal_handle.request.num
        sum=0
        for i in range(1,num+1):
            sum+=i
            feedback=Progress.Feedback()
            feedback.progress=i/num
            goal_handle.publish_feedback(feedback)
            self.get_logger().info(f"连续反馈中,进度{feedback.progress*100:.1f}%")

            # 处理中止
            if goal_handle.is_cancel_requested:
                goal_handle.canceled()
                return Progress.Result()
            
            time.sleep(1.0)

        # 2.响应最终结果
        goal_handle.succeed()
        result=Progress.Result()
        result.sum=sum
        self.get_logger().info("计算结果:%d " % result.sum)
        return result


def main():
    # 2.初始化 ROS2 客户端
    rclpy.init()
    # 4.调用spin函数,并传入节点对象
    rclpy.spin(ProgressActionServer())
    # 5.释放资源
    rclpy.shutdown()

if __name__ == '__main__':
    main()