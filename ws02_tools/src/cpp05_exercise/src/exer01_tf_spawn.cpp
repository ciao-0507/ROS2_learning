/*
需求：
步骤：
    1.包含头文件；
    2.初始化 ROS2 客户端；
    3.定义节点类：

    4.调用spin函数，并传入节点对象指针；
    5.释放资源 
*/

// 1.包含头文件；
#include "rclcpp/rclcpp.hpp"
#include "turtlesim/srv/spawn.hpp"

using namespace std::chrono_literals;
// 3.定义节点类：
class Exer01Spawn: public rclcpp::Node
{
public:
    Exer01Spawn():Node("exer01_spawn_node_cpp")
    {
        this->declare_parameter("x",3.0);
        this->declare_parameter("y",3.0);
        this->declare_parameter("theta",0.0);
        this->declare_parameter("turtle_name","turtle2");
        x=this->get_parameter("x").as_double();
        y=this->get_parameter("y").as_double();
        theta=this->get_parameter("theta").as_double();
        turtle_name=this->get_parameter("turtle_name").as_string();

        spawn_client_=this->create_client<turtlesim::srv::Spawn>("/spawn");
    }
    bool connect_server(){
        while(!spawn_client_->wait_for_service(1s)){
            if(!rclcpp::ok())
            {
                RCLCPP_INFO(rclcpp::get_logger("rclcpp"),"强制退出!");
                return false;
            }
            RCLCPP_INFO(rclcpp::get_logger("rclcpp"),"服务连接中......");
        }
        return true;
    }
    auto request(){
        auto req=std::make_shared<turtlesim::srv::Spawn::Request>();
        req->x=x;
        req->y=y;
        req->theta=theta;
        req->name=turtle_name;

        return spawn_client_->async_send_request(req);
    }

private:
    double_t x,y,theta;
    std::string turtle_name;
    rclcpp::Client<turtlesim::srv::Spawn>::SharedPtr spawn_client_;
};

int main(int argc, char *argv[])
{
    // 2.初始化 ROS2 客户端
    rclcpp::init(argc, argv);

    auto client_=std::make_shared<Exer01Spawn>();
    bool flag=client_->connect_server();
    if(!flag)
    {
        RCLCPP_INFO(rclcpp::get_logger("rclcpp"),"服务连接失败!");
    }

    auto response = client_->request();
    if(rclcpp::spin_until_future_complete(client_,response)==rclcpp::FutureReturnCode::SUCCESS)
    {
        RCLCPP_INFO(client_->get_logger(),"响应成功!");
        std::string name=response.get()->name;
        if(name.empty())
        {
            RCLCPP_INFO(client_->get_logger(),"您生成的乌龟因为重名导致生成失败!");
        }else{
            RCLCPP_INFO(client_->get_logger(),"您生成的乌龟成功!");
        }
    }
    else{
        RCLCPP_INFO(client_->get_logger(),"响应失败!");
    }
    
    // 5.释放资源
    rclcpp::shutdown();
    
    return 0;
}