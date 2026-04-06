#ifndef STAYINPOINT_HPP
#define STAYINPOINT_HPP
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

namespace behaviortree_nav {
    class StayInPoint : public BT::SyncActionNode {
    public:
        StayInPoint(const std::string& name, const BT::NodeConfiguration& config)
            : BT::SyncActionNode(name, config)
        {
            node_ = config.blackboard->get<rclcpp::Node::SharedPtr>("node");
            client_ptr_ = rclcpp_action::create_client<nav2_msgs::action::NavigateToPose>()
        }
    }
}

#endif
