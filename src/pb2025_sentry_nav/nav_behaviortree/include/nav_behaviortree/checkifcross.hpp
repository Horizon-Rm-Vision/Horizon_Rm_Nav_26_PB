#ifndef CHECKIFCROSS_HPP
#define CHECKIFCROSS_HPP
#include "behaviortree_cpp/bt_factory.h"
#include "behaviortree_cpp/loggers/groot2_publisher.h"
#include <iostream>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "std_msgs/msg/string.hpp"
namespace behaviortree_nav{
class CheckIfCross : public BT::ConditionNode
{
    private: rclcpp::Node::SharedPtr node_;
    public:
        CheckIfCross(const std::string& name,const BT::NodeConfiguration& config)
        :BT::ConditionNode(name ,config)
        {
            node_ = rclcpp::Node::make_shared("behaviortree_nav");
        }
        static BT::PortsList providedPorts()
        {
            return{
                BT::InputPort<int>("ifcross")
            };
        }
        BT::NodeStatus tick() override
        {
            int ifcross;
            if(!getInput("ifcross",ifcross))
            {
                RCLCPP_ERROR(node_->get_logger(),"cant get input ifcross");
                return BT::NodeStatus::FAILURE;
            }
            if(ifcross==1)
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