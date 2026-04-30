#ifndef CROSSQF_HPP
#define CROSSQF_HPP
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
#include "example_interfaces/msg/float32.hpp"

using NavigationAction = nav2_msgs::action::NavigateToPose;
namespace behaviortree_nav {
// 通过名称获取航点信息并导航的行为树节点
class CrossQF : public BT::SyncActionNode
{
private:
    rclcpp::Node::SharedPtr node_;
    rclcpp::Client<wp_map_tools::srv::GetWaypointByName>::SharedPtr client_;
    rclcpp_action::Client<NavigationAction>::SharedPtr nav_client_;
    rclcpp::Publisher<example_interfaces::msg::Float32>::SharedPtr publisher_;

public:
    CrossQF(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config)
    {
        node_ = rclcpp::Node::make_shared("behaviortree_nav");
        client_ = node_->create_client<wp_map_tools::srv::GetWaypointByName>("waterplus/get_waypoint_name");
        nav_client_ = rclcpp_action::create_client<NavigationAction>(node_, "/navigate_to_pose");
        publisher_ = node_->create_publisher<example_interfaces::msg::Float32>("cmd_spin", 10);
    }

    static BT::PortsList providedPorts()
    {
        return { BT::InputPort<std::string>("waypoint_name"),
                 BT::InputPort<int>("z"),
                 BT::OutputPort<int>("ifcross")
         };
    }

    BT::NodeStatus tick() override
    {
        // 从输入端口获取航点名称
        std::string waypoint_name;
        example_interfaces::msg::Float32 twist_msg;
        if (!getInput("waypoint_name", waypoint_name))
        {
            RCLCPP_ERROR(node_->get_logger(), "Missing required input [waypoint_name]");
            return BT::NodeStatus::FAILURE;
        }
        if(!getInput("z",twist_msg.data))
        {
            RCLCPP_ERROR(node_->get_logger(), "Missing required input [z]");
            return BT::NodeStatus::FAILURE;
        }
        publisher_->publish(twist_msg);
        while (!client_->wait_for_service(std::chrono::seconds(1)))
        {
            if (!rclcpp::ok())
            {
                RCLCPP_ERROR(node_->get_logger(), "Interrupted while waiting for the service. Exiting.");
                setOutput<int>("ifcross", 0);
                return BT::NodeStatus::FAILURE;
            }
            RCLCPP_INFO(node_->get_logger(), "Service not available, waiting again...");
        }

        // 调用服务获取航点信息
        auto request = std::make_shared<wp_map_tools::srv::GetWaypointByName::Request>();
        request->name = waypoint_name;

        RCLCPP_INFO(node_->get_logger(), "Sending request for waypoint: %s", waypoint_name.c_str());
        auto future = client_->async_send_request(request);

        // 等待服务响应
        if (rclcpp::spin_until_future_complete(node_, future) == rclcpp::FutureReturnCode::SUCCESS)
        {
            auto response = future.get();
            RCLCPP_INFO(node_->get_logger(), "Received waypoint: name = %s (%.2f, %.2f)",
                        response->name.c_str(),
                        response->pose.position.x,
                        response->pose.position.y);

            // 等待导航动作服务器上线
            while (!nav_client_->wait_for_action_server(std::chrono::seconds(1)))
            {
                if (!rclcpp::ok())
                {
                    RCLCPP_ERROR(node_->get_logger(), "Interrupted while waiting for the action server. Exiting.");
                    setOutput<int>("ifcross", 0);
                    return BT::NodeStatus::FAILURE;
                }
                RCLCPP_INFO(node_->get_logger(), "Action server not available, waiting again...");
            }

            // 创建导航目标
            auto goal_msg = NavigationAction::Goal();
            goal_msg.pose.header.frame_id = "map";
            goal_msg.pose.header.stamp = node_->get_clock()->now();
            goal_msg.pose.pose = response->pose;
            // 发送导航目标
            RCLCPP_INFO(node_->get_logger(), "Sending navigation goal to (%.2f, %.2f)",
                        response->pose.position.x,
                        response->pose.position.y);

            auto goal_handle_future = nav_client_->async_send_goal(goal_msg);
            // 等待目标被接受
            if (rclcpp::spin_until_future_complete(node_, goal_handle_future) != rclcpp::FutureReturnCode::SUCCESS)
            {
                RCLCPP_ERROR(node_->get_logger(), "Failed to send navigation goal");
                setOutput<int>("ifcross", 0);
                return BT::NodeStatus::FAILURE;
            }
            auto goal_handle = goal_handle_future.get();
            if (!goal_handle){
                RCLCPP_ERROR(node_->get_logger(),"Goal was rejected by the action server");
                setOutput<int>("ifcross", 0);
                return BT::NodeStatus::FAILURE;
            }
            auto nav_result=nav_client_->async_get_result(goal_handle);
            if(rclcpp::spin_until_future_complete(node_,nav_result)==rclcpp::FutureReturnCode::SUCCESS)
            {
                auto result = nav_result.get();
                if(result.code==rclcpp_action::ResultCode::SUCCEEDED)
                {
                    RCLCPP_INFO(node_->get_logger(),"Navigation succeeded");
                    setOutput<int>("ifcross", 1);
                    return BT::NodeStatus::SUCCESS;
                }
                else
                {
                    RCLCPP_ERROR(node_->get_logger(),"Navigation failed");
                    setOutput<int>("ifcross", 0);
                    return BT::NodeStatus::FAILURE;
                }
            }
            else
            {
                RCLCPP_ERROR(node_->get_logger(), "Failed to get navigation result");
                setOutput<int>("ifcross", 0);
                return BT::NodeStatus::FAILURE;
            }
        }
        else
        {
            RCLCPP_ERROR(node_->get_logger(), "Failed to call service get_waypoint_by_name");
            setOutput<int>("ifcross", 0);
            return BT::NodeStatus::FAILURE;
        }
    }
};
}
#endif
