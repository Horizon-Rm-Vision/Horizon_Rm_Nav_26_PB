#ifndef CHECKTIME_HPP
#define CHECKTIME_HPP
#include "behaviortree_cpp/bt_factory.h"
#include "behaviortree_cpp/loggers/groot2_publisher.h"
#include <iostream>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "std_msgs/msg/string.hpp"
namespace behaviortree_nav{
class CheckTime : public BT::ConditionNode
{
    private: rclcpp::Node::SharedPtr node_;
    public:
        CheckTime(const std::string& name,const BT::NodeConfiguration& config)
        :BT::ConditionNode(name ,config)
        {
            node_ = rclcpp::Node::make_shared("behaviortree_nav");
        }
        static BT::PortsList providedPorts()
        {
            return{
                BT::InputPort<int>("stage_remain_time")
            };
        }
        BT::NodeStatus tick() override
        {
            int stage_remain_time;
            if(!getInput("stage_remain_time",stage_remain_time))
            {
                RCLCPP_ERROR(node_->get_logger(),"cant get input stage_remain_time");
                return BT::NodeStatus::FAILURE;
            }
            if(stage_remain_time >= 360)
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