/*
需求：编写静态坐标变换程序，执行时传入两个坐标系的相对位姿关系以及父子级坐标系id，
     程序运行发布静态坐标变换
     ros2 run 包 可执行程序名 x y z roll pitch yaw frame child_frame
流程：
    0.判断传入的参数是否合法
    1.创建广播对象
    2.组织并发布数据
*/

// 1.包含头文件；
#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/static_transform_broadcaster.h"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2/LinearMath/Quaternion.h"

// 3.定义节点类：
class TFStaticBroadcaster: public rclcpp::Node
{
public:
    TFStaticBroadcaster(char *argv[]):Node("tf_static_broadcaster_node_cpp")
    {
    // 1.创建广播对象
    broadcaster_=std::make_shared<tf2_ros::StaticTransformBroadcaster>(this);
    pub_static_tf(argv);
  }
  
  private:
  std::shared_ptr<tf2_ros::StaticTransformBroadcaster> broadcaster_;
  // 2.组织并发布数据
  void pub_static_tf(char *argv[])
    {
      // 组织消息
      geometry_msgs::msg::TransformStamped transform;
      transform.header.stamp=this->now();
      transform.header.frame_id=argv[7];
      transform.child_frame_id=argv[8];
      // 设置偏移量
      transform.transform.translation.x =atof(argv[1]);
      transform.transform.translation.y =atof(argv[2]);
      transform.transform.translation.z =atof(argv[3]);
      // 设置四元数
      // 将欧拉角转换成四元数
      tf2::Quaternion qtn;
      qtn.setRPY(atof(argv[4]),atof(argv[5]),atof(argv[6]));
      transform.transform.rotation.x=qtn.x();
      transform.transform.rotation.y=qtn.y();
      transform.transform.rotation.z=qtn.z();
      transform.transform.rotation.w=qtn.w();
      // 发布
      broadcaster_->sendTransform(transform);
    }
};

int main(int argc, char *argv[])
{
    // 0.判断传入的参数是否合法
    if(argc!=9)
    {
      RCLCPP_ERROR(rclcpp::get_logger("rclcpp"),"传入的参数不合法!");
      return 1;
    }
    // 2.初始化 ROS2 客户端
    rclcpp::init(argc, argv);

    // 4.调用spin函数，并传入节点对象指针
    rclcpp::spin(std::make_shared<TFStaticBroadcaster>(argv));

    // 5.释放资源
    rclcpp::shutdown();
    
    return 0;
}