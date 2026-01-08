/*
需求：创建参数服务端，并操作参数（增删改查）
流程：
    自定义节点类
    1.增
    2.查
    3.改
    4.删
*/

// 1.包含头文件；
#include "rclcpp/rclcpp.hpp"

// 3.定义节点类：
class MyParamServer: public rclcpp::Node
{
public:
    MyParamServer():Node("param_server_node_cpp",rclcpp::NodeOptions().allow_undeclared_parameters(true))
    {
        RCLCPP_INFO(this->get_logger(),"参数服务端创建了");

    }
    // 1.增
    void declare_param(){
        RCLCPP_INFO(this->get_logger(),"-----增-----");
        this->declare_parameter("car_name","tiger");
        this->declare_parameter("width",1.55);
        this->declare_parameter("wheels",5);

        //也可以设置新参数，但要保证rclcpp::NodeOptions().allow_undeclared_parameters(true)被调用
        this->set_parameter(rclcpp::Parameter("height",2.00));
    }
    // 2.查
    void get_param(){
        RCLCPP_INFO(this->get_logger(),"-----查-----");
        //获得指定参数
        auto car = this->get_parameter("car_name");
        RCLCPP_INFO(this->get_logger(),"%s = %s",car.as_string().c_str(),car.as_string().c_str());

        //获得一些参数
        auto params = this->get_parameters({"car_name","width","wheels"});
        for (auto &&param : params)
        {
            RCLCPP_INFO(this->get_logger(),"(%s = %s)",param.get_name().c_str(),param.value_to_string().c_str());
        }
        
        //判断是否包含
        RCLCPP_INFO(this->get_logger(),"是否包含car_name? %d",this->has_parameter("car_name"));
        RCLCPP_INFO(this->get_logger(),"是否包含height? %d",this->has_parameter("height"));
    }
    // 3.改
    void update_param(){
        RCLCPP_INFO(this->get_logger(),"-----改-----");
        this->set_parameter(rclcpp::Parameter("width",1.75));
    }
    // 4.删
    void del_param(){
        RCLCPP_INFO(this->get_logger(),"-----删-----");
        // this->undeclare_parameter("car_name");  //不能删除声明的参数
        RCLCPP_INFO(this->get_logger(),"删除前还包含height吗 %d",this->has_parameter("height"));
        this->undeclare_parameter("height"); //可以删除没有声明然后设置的函数
        RCLCPP_INFO(this->get_logger(),"删除后还包含height吗 %d",this->has_parameter("height"));
    }

private:


};

int main(int argc, char *argv[])
{
    // 2.初始化 ROS2 客户端
    rclcpp::init(argc, argv);

    // 4.调用spin函数，并传入节点对象指针
    auto node = std::make_shared<MyParamServer>();
    node->declare_param();
    node->get_param();
    node->update_param();
    node->del_param();  
    rclcpp::spin(node);

    // 5.释放资源
    rclcpp::shutdown();
    
    return 0;
}