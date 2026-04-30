#ifndef WAIT_HPP
#define WAIT_HPP
#include "behaviortree_cpp/bt_factory.h"
#include "behaviortree_cpp/loggers/groot2_publisher.h"
#include <iostream>
#include "wp_map_tools/srv/get_waypoint_by_name.hpp"
#include "wp_map_tools/msg/waypoint.hpp"
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "std_msgs/msg/string.hpp"
#include "geometry_msgs/msg/twist.hpp"
namespace behaviortree_nav {
// 通过名称获取航点信息并导航的行为树节点
class Wait : public BT::SyncActionNode{
    private:
        rclcpp::Node::SharedPtr node_;
        rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_pub;
    public:
        static BT::PortsList providedPorts() {
            return {};
        }
        Wait(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config)
        {
            node_ = rclcpp::Node::make_shared("behaviortree_nav");
            cmd_vel_pub = node_->create_publisher<geometry_msgs::msg::Twist>("red_standard_robot1/cmd_vel", 10);
        }
        BT::NodeStatus tick() override
        {
        geometry_msgs::msg::Twist msg;
        msg.angular.z = 0.0;
        cmd_vel_pub->publish(msg);
        return BT::NodeStatus::SUCCESS;
        }
};
}
#endif