#ifndef WAITINGFORBEGIN_HPP
#define WAITINGFORBEGIN_HPP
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
#include "geometry_msgs/msg/twist.hpp"
namespace behaviortree_nav {
class waitingforbegin : public BT::ConditionNode
{
    private: rclcpp::Node::SharedPtr node_;
             rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_pub;
    public:
        waitingforbegin(const std::string& name,const BT::NodeConfiguration& config)
        :BT::ConditionNode(name ,config)
        {
            node_ = rclcpp::Node::make_shared("waitingforbegin");
        }
        static BT::PortsList providedPorts()
        {
            return{
                BT::InputPort<int>("game_status")
            };
        }
        BT::NodeStatus tick() override
        {
            int game_status;
            if(!getInput("game_status",game_status))
            {
                RCLCPP_ERROR(node_->get_logger(),"cant get input game_status");
                return BT::NodeStatus::FAILURE;
            }
            if(game_status!=4)
            {
                geometry_msgs::msg::Twist msg;
                msg.angular.z = 0.0;
                cmd_vel_pub->publish(msg);
                return BT::NodeStatus::SUCCESS;
            }
        }
};
}
#endif