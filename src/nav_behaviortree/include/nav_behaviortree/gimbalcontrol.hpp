#ifndef GIMBALCONTROL_HPP
#define GIMBALCONTROL_HPP
#include "behaviortree_cpp/bt_factory.h"
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"
namespace behaviortree_nav {
class CheckGimbalControl : public BT::ConditionNode
{
    private: 
        rclcpp::Node::SharedPtr node_;
        rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr publisher_;
    public:
        CheckGimbalControl(const std::string& name,const BT::NodeConfiguration& config)
        :BT::ConditionNode(name ,config)
        {
            node_ = rclcpp::Node::make_shared("behaviortree_nav");
            publisher_ = node_->create_publisher<std_msgs::msg::Int32>("gimbal_dk", 10);
        }
        static BT::PortsList providedPorts()
        {
            return{
                BT::InputPort<float>("yaw"),
                BT::InputPort<int>("point_id")
            };
        }
        BT::NodeStatus tick() override
        {
            float yaw;
            int point_id;
            if(!getInput<float>("yaw",yaw))
            {
                RCLCPP_ERROR(node_->get_logger(),"cant get input yaw");
                return BT::NodeStatus::FAILURE;
            }
            if(!getInput<int>("point_id",point_id))
            {
                RCLCPP_ERROR(node_->get_logger(),"cant get input point_id");
                return BT::NodeStatus::FAILURE;
            }
            switch(point_id)
            {
                case 1:
                    if(yaw==180.0)
                    {
                        std_msgs::msg::Int32 msg;
                        msg.data = 1;
                        publisher_->publish(msg);
                        return BT::NodeStatus::SUCCESS;
                    }
                    else
                    {
                        return BT::NodeStatus::FAILURE;
                    }
                case 2:
                    if(yaw==90.0)
                    {
                        std_msgs::msg::Int32 msg;
                        msg.data = 1;
                        publisher_->publish(msg);
                        return BT::NodeStatus::SUCCESS;
                    }
                    else
                    {
                        return BT::NodeStatus::FAILURE;
                    }
                case 3:
                    if(yaw==0.0)
                    {
                        std_msgs::msg::Int32 msg;
                        msg.data = 1;
                        publisher_->publish(msg);
                        return BT::NodeStatus::SUCCESS;
                    }
                    else
                    {
                        return BT::NodeStatus::FAILURE;
                    }
                default:
                    RCLCPP_ERROR(node_->get_logger(),"Invalid point_id");
                    return BT::NodeStatus::FAILURE;
            }
        }
};
}  

#endif