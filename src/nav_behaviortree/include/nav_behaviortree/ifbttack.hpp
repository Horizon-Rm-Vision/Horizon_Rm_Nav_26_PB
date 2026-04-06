#ifndef IFBTTACK_HPP
#define IFBTTACK_HPP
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
class cfbttack : public BT::ConditionNode
{
    private: rclcpp::Node::SharedPtr node_;
    public:
        cfbttack(const std::string& name,const BT::NodeConfiguration& config)
        :BT::ConditionNode(name ,config)
        {
            node_ = rclcpp::Node::make_shared("behaviortree_nav");
        }
        static BT::PortsList providedPorts()
        {
            return{
                BT::InputPort<int>("blood"),
                BT::InputPort<int>("bullets")
            };
        }
        BT::NodeStatus tick() override
        {
            int blood,bullets;
            if(!getInput("blood",blood))
            {
                RCLCPP_ERROR(node_->get_logger(),"cant get input blood");
                return BT::NodeStatus::FAILURE;
            }
            if(!getInput("bullets",bullets))
            {
                RCLCPP_ERROR(node_->get_logger(),"cant get input bullets");
                return BT::NodeStatus::FAILURE;
            }
            if(blood>=100&&blood<300)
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