#ifndef IFSTART_HPP
#define IFSTART_HPP
#include "behaviortree_cpp/bt_factory.h"
#include "behaviortree_cpp/loggers/groot2_publisher.h"
#include <iostream>
#include "wp_map_tools/srv/get_waypoint_by_name.hpp"
#include "wp_map_tools/msg/waypoint.hpp"
#include <memory>
#include "nav2_msgs/action/navigate_to_pose.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "std_msgs/msg/string.hpp"
namespace behaviortree_nav{
class ifStart : public BT::ConditionNode
{
    private:
    rclcpp::Node::SharedPtr node_;
    public:
    ifStart(const std::string&name,const BT::NodeConfiguration& config):BT::ConditionNode(name,config)
    {
        node_=rclcpp::Node::make_shared("behaviortree_nav");
    }
    static BT::PortsList providedPorts()
    {
        return BT::PortsList{
            BT::InputPort<int>("game_progress")
        };
    }
    BT::NodeStatus tick() override
    {
        int game_progress;
        if(!getInput("game_progress",game_progress))
        {
            RCLCPP_INFO(node_->get_logger(),"cant get input game_progress");
            return BT::NodeStatus::FAILURE;
        }
        switch(game_progress)
        {
            case 0:
                return BT::NodeStatus::FAILURE;
            case 1:
                return BT::NodeStatus::FAILURE;
            case 2:
                return BT::NodeStatus::FAILURE;
            case 3:
                return BT::NodeStatus::FAILURE;
            case 4:
                return BT::NodeStatus::SUCCESS;
            default:
                RCLCPP_ERROR(node_->get_logger(),"unknown game_progress value: %d",game_progress);
                return BT::NodeStatus::FAILURE;
        }
    }
};
}
#endif