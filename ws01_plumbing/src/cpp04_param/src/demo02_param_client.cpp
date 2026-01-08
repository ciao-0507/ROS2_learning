/*
需求：创建参数客户端，查询或修改服务端参数
自定义节点类：
    1.创建参数客户端对象
    2.连接服务端
    3.参数查询
    4.修改参数
*/

// 1.包含头文件；
#include "rclcpp/rclcpp.hpp"

using namespace std::chrono_literals;

// 3.定义节点类：
class MyParamClient: public rclcpp::Node
{
public:
    MyParamClient():Node("param_client_node_cpp")
    {
        RCLCPP_INFO(this->get_logger(),"参数客户端创建了");
        // 1.创建参数客户端对象
        param_client_=std::make_shared<rclcpp::SyncParametersClient>(this,"param_server_node_cpp");
        // 参数1：当前对象所依赖的节点  参数2：参数服务端节点名称
        /*
        问题：服务通信通过「服务话题」关联，而为什么参数客户端是通过参数服务端的节点名称建立关联？
        答：
            1.参数服务端启动后，底层封装了多个服务通信的服务端
            2.每个服务端的话题都是采用「/服务节点名称/xxx」的方式命名，xxx为 "list_parameters" "set_parameters"等
            3.参数客户端创建后，也会封装多个服务通信的客户端
            4.客户端为与服务端建立关联，也要使用相同的话题，因此客户端创建时需要传入服务端节点名称
        */
    }
    // 2.连接服务端
    bool connect_server(){
        while (!param_client_->wait_for_service(1s))
        {
            if(!rclcpp::ok())
            {
                return false;
            }
            RCLCPP_INFO(this->get_logger(),"服务连接中....");
        }
        return true;
    }
    // 3.参数查询
    void get_param()
    {
        RCLCPP_INFO(this->get_logger(),"-----参数查询操作-----");
        //获取某个参数
        std::string car_name=param_client_->get_parameter<std::string>("car_name");
        double width=param_client_->get_parameter<double>("width");
        RCLCPP_INFO(this->get_logger(),"car_name=%s",car_name.c_str());
        RCLCPP_INFO(this->get_logger(),"wifth=%.2f",width);
        //获取多个参数
        auto params = param_client_->get_parameters({"car_name","width","wheels"});
        for (auto &&param : params)
        {
            RCLCPP_INFO(this->get_logger(),"(%s = %s)",param.get_name().c_str(),param.value_to_string().c_str());
        }
        //判断是否包含某个参数
        RCLCPP_INFO(this->get_logger(),"是否包含car_name? %d",param_client_->has_parameter("car_name"));
        RCLCPP_INFO(this->get_logger(),"是否包含height? %d",param_client_->has_parameter("height"));
    }
    // 4.修改参数
    void update_param()
    {
        RCLCPP_INFO(this->get_logger(),"-----参数修改操作-----");
        param_client_->set_parameters({
            rclcpp::Parameter("car_name","pig"),
            rclcpp::Parameter("width",3.0),
            rclcpp::Parameter("length",5.0)
        });
        RCLCPP_INFO(this->get_logger(), "新设置的参数：%.2f", param_client_->get_parameter<double>("length"));
    }

private:
    rclcpp::SyncParametersClient::SharedPtr param_client_;

};

int main(int argc, char *argv[])
{
    // 2.初始化 ROS2 客户端
    rclcpp::init(argc, argv);

    // 4.调用spin函数，并传入节点对象指针
    auto client = std::make_shared<MyParamClient>();
    bool flag = client->connect_server();
    if(!flag){
        return 0;
    }
    client->get_param();
    client->update_param();
    client->get_param();
    
    // 5.释放资源
    rclcpp::shutdown();
    
    return 0;
}