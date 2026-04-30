#ifndef IFATTACK_HPP
#define IFATTACK_HPP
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
class ifattack : public BT::ConditionNode
{
    private: rclcpp::Node::SharedPtr node_;
    public:
        ifattack(const std::string& name,const BT::NodeConfiguration& config)
        :BT::ConditionNode(name ,config)
        {
            node_ = rclcpp::Node::make_shared("behaviortree_nav");
        }
        static BT::PortsList providedPorts()
        {
            return{
                BT::InputPort<int>("current_hp"),
                BT::InputPort<int>("stage_remain_time")
            };
        }
        BT::NodeStatus tick() override
        {
            int current_hp,stage_remain_time;
            if(!getInput("current_hp",current_hp))
            {
                RCLCPP_ERROR(node_->get_logger(),"cant get input blood");
                return BT::NodeStatus::FAILURE;
            }
            if(!getInput("stage_remain_time",stage_remain_time))
            {
                RCLCPP_ERROR(node_->get_logger(),"cant get input bullets");
                return BT::NodeStatus::FAILURE;
            }
            if(current_hp>=300)
            {
                return BT::NodeStatus::SUCCESS;
            }
            else
            {
                return BT::NodeStatus::FAILURE;
            }
        }

};
}
#endif