#ifndef CHANGEMODE_HPP
#define CHANGEMODE_HPP
#include "behaviortree_cpp/bt_factory.h"
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int8.hpp"

namespace behaviortree_nav
{
class changeMode : public BT::SyncActionNode
{
private:
    rclcpp::Node::SharedPtr node_;
    rclcpp::Publisher<std_msgs::msg::Int8>::SharedPtr form_pub_;

public:
    changeMode(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config)
    {
        node_ = rclcpp::Node::make_shared("behaviortree_nav_change_mode");
        form_pub_ = node_->create_publisher<std_msgs::msg::Int8>("form", 10);
    }

    static BT::PortsList providedPorts()
    {
        return {BT::InputPort<int>("form")};
    }

    BT::NodeStatus tick() override
    {
        int form;
        if(!getInput("form", form))
{
    RCLCPP_ERROR(node_->get_logger(),"cant get input form");
    return BT::NodeStatus::FAILURE;
}
        std_msgs::msg::Int8 msg;
        msg.data = form;
        form_pub_->publish(msg);
        return BT::NodeStatus::SUCCESS;
    }
};

}  // namespace behaviortree_nav

#endif