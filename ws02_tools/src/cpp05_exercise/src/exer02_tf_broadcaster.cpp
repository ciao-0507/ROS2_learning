// 1.包含头文件；
#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/transform_broadcaster.h"
#include "turtlesim/msg/pose.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2/LinearMath/Quaternion.h"

// 3.定义节点类：
class TFDynaBroadcaster: public rclcpp::Node
{
public:
    TFDynaBroadcaster():Node("tf_dyna_broadcaster_node_cpp")
    {
        this->declare_parameter("turtle","turtle1");
        turtle=this->get_parameter("turtle").as_string();
        // 1.创建动态广播器
        broadcaster_=std::make_shared<tf2_ros::TransformBroadcaster>(this);
        // 2.创建乌龟位姿订阅方
        pose_sub_=this->create_subscription<turtlesim::msg::Pose>("/"+turtle+"/pose",10,
            std::bind(&TFDynaBroadcaster::do_pose,this,std::placeholders::_1)
        );
        // 3.回调函数中获取乌龟位姿，成相对关系，并发布

    }

private:
    std::string turtle;
    void do_pose(const turtlesim::msg::Pose::SharedPtr pose){
    // 组织消息
        geometry_msgs::msg::TransformStamped ts;

        ts.header.stamp = this->now();
        ts.header.frame_id="world";
        ts.child_frame_id=turtle;
        ts.transform.translation.x=pose->x;
        ts.transform.translation.y=pose->y;
        ts.transform.translation.z=0.0;

        tf2::Quaternion qtn;
        qtn.setRPY(0,0,pose->theta);

        ts.transform.rotation.x=qtn.x();
        ts.transform.rotation.y=qtn.y();
        ts.transform.rotation.z=qtn.z();
        ts.transform.rotation.w=qtn.w();

        broadcaster_->sendTransform(ts);
    }
    std::shared_ptr<tf2_ros::TransformBroadcaster> broadcaster_;
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr pose_sub_;
};

int main(int argc, char *argv[])
{
    // 2.初始化 ROS2 客户端
    rclcpp::init(argc, argv);

    // 4.调用spin函数，并传入节点对象指针
    rclcpp::spin(std::make_shared<TFDynaBroadcaster>());

    // 5.释放资源
    rclcpp::shutdown();
    
    return 0;
}