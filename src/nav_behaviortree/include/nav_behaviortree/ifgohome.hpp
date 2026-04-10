#ifndef IFFINDENEMY_H
#define IFFINDENEMY_H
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
class ifGoHome : public BT::ConditionNode
{ 
    private:
        rclcpp::Node::SharedPtr node_;
    public:
        ifGoHome(const std::string& name,const BT::NodeConfiguration& config):BT::ConditionNode(name,config)
        {
            node_=rclcpp::Node::make_shared("behaviortree_nav");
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
        else
        {
            RCLCPP_INFO(node_->get_logger(),"ifGoHome: blood=%d",current_hp);
            if(current_hp<100)
            {
                return BT::NodeStatus::SUCCESS;
                RCLCPP_INFO(node_->get_logger(),"ifGoHome: go home");
            }
            else
            {
                return BT::NodeStatus::FAILURE;
            }
        }
        // if(!getInput("bullets",bullets))
        // {
        //     RCLCPP_ERROR(node_->get_logger(),"cant get input bullets");
        //     return BT::NodeStatus::FAILURE;
        // }
        // else
        // {
        //     RCLCPP_INFO(node_->get_logger(),"ifGoHome: bullets=%d",bullets);
        // }
    }
};
}
#endif