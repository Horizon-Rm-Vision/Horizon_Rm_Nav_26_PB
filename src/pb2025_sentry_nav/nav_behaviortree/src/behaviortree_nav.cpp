#include "behaviortree_cpp/bt_factory.h"
#include "behaviortree_cpp/loggers/groot2_publisher.h"
#include "behaviortree_cpp/xml_parsing.h"
#include <iostream>
#include "nav_behaviortree/navtogo.hpp"
#include "nav_behaviortree/waypoint.hpp"
#include "nav_behaviortree/ifattack.hpp"
#include "nav_behaviortree/ifgohome.hpp"
#include "nav_behaviortree/ifstart.hpp"
#include "nav_behaviortree/topic2black.hpp"
#include "nav_behaviortree/changemode.hpp"
#include "nav_behaviortree/gimbalcontrol.hpp"
#include "nav_behaviortree/crhome.hpp"
#include "nav_behaviortree/crossqf.hpp"
#include "nav_behaviortree/checktime.hpp"
#include "nav_behaviortree/checkifcross.hpp"
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"
int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    
    // 创建节点
    auto node = rclcpp::Node::make_shared("behaviortree_nav");
    
    // BT::Blackboard::Ptr blackboard = BT::Blackboard::create();
    // 声明参数（默认值留空，实际值由yaml提供）
    node->declare_parameter("tree_xml_file", "");
    
    // 获取参数
    std::string tree_xml_file;
    node->get_parameter("tree_xml_file", tree_xml_file);
    if (tree_xml_file.empty())
    {
        RCLCPP_ERROR(node->get_logger(), "Parameter [tree_xml_file] is empty. Please set it in yaml or launch arguments.");
        rclcpp::shutdown();
        return 1;
    }
    
    // 创建行为树工厂
    BT::BehaviorTreeFactory factory;
    BT::Blackboard::Ptr blackboard = BT::Blackboard::create();

    // 注册自定义节点
    factory.registerNodeType<behaviortree_nav::GetWaypointByNameAndNavigate>("GetWaypointByNameAndNavigate");
    factory.registerNodeType<behaviortree_nav::ifattack>("ifattack");
    factory.registerNodeType<behaviortree_nav::ifGoHome>("ifGoHome");
    factory.registerNodeType<behaviortree_nav::ifStart>("ifStart");
    factory.registerNodeType<behaviortree_nav::topic2black>("topic2black");
    // factory.registerNodeType<behaviortree_nav::Wait>("Wait");
    factory.registerNodeType<behaviortree_nav::WaypointByName>("WaypointByName");
    factory.registerNodeType<behaviortree_nav::changeMode>("changeMode");
    factory.registerNodeType<behaviortree_nav::CheckGimbalControl>("CheckGimbalControl");
    factory.registerNodeType<behaviortree_nav::CrHome>("CrHome");
    factory.registerNodeType<behaviortree_nav::CrossQF>("CrossQF");
    factory.registerNodeType<behaviortree_nav::CheckTime>("CheckTime");
    factory.registerNodeType<behaviortree_nav::CheckIfCross>("CheckIfCross");
    // 从XML文件加载行为树
    RCLCPP_INFO(node->get_logger(), "Loading behavior tree from file: %s", tree_xml_file.c_str());
    // auto tree = factory.createTreeFromFile(tree_xml_file);
    // auto tree = factory.createTree("MainTree");
    factory.registerBehaviorTreeFromFile(tree_xml_file);

// 创建主行为树（ID 必须与 XML 中 BehaviorTree ID 一致）
    auto tree = factory.createTree("MainTree", blackboard);
    // BT::Tree tree = factory.createTreeFromFile(tree_xml_file, blackboard);
    
    // 创建Groot2监控器（可选）
    auto groot_monitor = std::make_unique<BT::Groot2Publisher>(tree, 1800);
    // std::thread bt_thread([&]() { tree.tickWhileRunning(); });
    // rclcpp::spin(node);  // 主线程处理ROS消息
    // // 执行行为树
    tree.tickWhileRunning();
    rclcpp::shutdown();
    // rclcpp::shutdown();
    // bt_thread.join();
    return 0;
}