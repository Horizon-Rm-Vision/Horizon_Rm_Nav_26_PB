#ifndef WAYPOINT_HPP
#define WAYPOINT_HPP

#include "behaviortree_cpp/bt_factory.h"
#include "behaviortree_cpp/loggers/groot2_publisher.h"
#include <iostream>
#include <vector>
#include <string>
#include "wp_map_tools/srv/get_waypoint_by_name.hpp"
#include "wp_map_tools/msg/waypoint.hpp"
#include <memory>
#include "nav2_msgs/action/navigate_through_poses.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "std_msgs/msg/string.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <tf2_ros/static_transform_broadcaster.h>  // 添加头文件

using NavigateThroughPoses = nav2_msgs::action::NavigateThroughPoses;

namespace behaviortree_nav {

// 通过9个航点名称获取航点信息并进行连续导航
// 前8个为路过点（不减速），第9个为停止点
class WaypointByName : public BT::SyncActionNode
{
private:
    rclcpp::Node::SharedPtr node_;
    rclcpp::Client<wp_map_tools::srv::GetWaypointByName>::SharedPtr client_;
    rclcpp_action::Client<NavigateThroughPoses>::SharedPtr nav_client_;
    std::shared_ptr<tf2_ros::StaticTransformBroadcaster> tf_static_broadcaster_;  // 静态TF广播器

public:
    WaypointByName(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config)
    {
        node_ = rclcpp::Node::make_shared("behaviortree_nav");
        client_ = node_->create_client<wp_map_tools::srv::GetWaypointByName>("waterplus/get_waypoint_name");
        nav_client_ = rclcpp_action::create_client<NavigateThroughPoses>(node_, "navigate_through_poses");

        // 初始化静态TF广播器，发布 base_footprint -> base_link 的恒等变换
        tf_static_broadcaster_ = std::make_shared<tf2_ros::StaticTransformBroadcaster>(node_);

        geometry_msgs::msg::TransformStamped transform;
        transform.header.stamp = node_->get_clock()->now();
        transform.header.frame_id = "base_footprint";   // 父坐标系
        transform.child_frame_id = "base_link";         // 子坐标系
        transform.transform.translation.x = 0.0;
        transform.transform.translation.y = 0.0;
        transform.transform.translation.z = 0.0;
        transform.transform.rotation.x = 0.0;
        transform.transform.rotation.y = 0.0;
        transform.transform.rotation.z = 0.0;
        transform.transform.rotation.w = 1.0;

        tf_static_broadcaster_->sendTransform(transform);
        RCLCPP_INFO(node_->get_logger(), "Published static transform from base_footprint to base_link");
    }

    static BT::PortsList providedPorts()
    {
        return { 
            BT::InputPort<std::string>("waypoint_name1"),
            BT::InputPort<std::string>("waypoint_name2"),
            BT::InputPort<std::string>("waypoint_name3"),
            BT::InputPort<std::string>("waypoint_name4"),
            BT::InputPort<std::string>("waypoint_name5"),
            BT::InputPort<std::string>("waypoint_name6"),
            BT::InputPort<std::string>("waypoint_name7"),
            BT::InputPort<std::string>("waypoint_name8"),
            BT::InputPort<std::string>("waypoint_name9"),
            BT::InputPort<std::string>("waypoint_name10"),
            BT::InputPort<std::string>("waypoint_name11"),
            BT::InputPort<std::string>("waypoint_name12"),
            BT::InputPort<std::string>("waypoint_name13"),
            BT::InputPort<std::string>("waypoint_name14"),
            BT::InputPort<std::string>("waypoint_name15"),
            BT::InputPort<std::string>("waypoint_name16")
        }; 
    }

    BT::NodeStatus tick() override
    {
        // 从输入端口获取9个航点名称
        std::vector<std::string> waypoint_names(16);
        if (!getInput("waypoint_name1", waypoint_names[0]) ||
            !getInput("waypoint_name2", waypoint_names[1]) ||
            !getInput("waypoint_name3", waypoint_names[2]) ||
            !getInput("waypoint_name4", waypoint_names[3]) ||
            !getInput("waypoint_name5", waypoint_names[4]) ||
            !getInput("waypoint_name6", waypoint_names[5]) ||
            !getInput("waypoint_name7", waypoint_names[6]) ||
            !getInput("waypoint_name8", waypoint_names[7]) ||
            !getInput("waypoint_name9", waypoint_names[8]) ||
            !getInput("waypoint_name10", waypoint_names[9]) ||
            !getInput("waypoint_name11", waypoint_names[10]) ||
            !getInput("waypoint_name12", waypoint_names[11]) ||
            !getInput("waypoint_name13", waypoint_names[12])||
            !getInput("waypoint_name14", waypoint_names[13])||
            !getInput("waypoint_name15", waypoint_names[14])||
            !getInput("waypoint_name16", waypoint_names[15]))
        {
            RCLCPP_ERROR(node_->get_logger(), "Missing required input [waypoint_nameX]");
            return BT::NodeStatus::FAILURE;
        }

        // 等待服务可用
        while (!client_->wait_for_service(std::chrono::seconds(1)))
        {
            if (!rclcpp::ok())
            {
                RCLCPP_ERROR(node_->get_logger(), "Interrupted while waiting for the service. Exiting.");
                return BT::NodeStatus::FAILURE;
            }
            RCLCPP_INFO(node_->get_logger(), "Service not available, waiting again...");
        }

        // 存储所有航点的位姿
        std::vector<geometry_msgs::msg::Pose> waypoint_poses;

        // 依次调用服务获取每个航点的位姿
        for (size_t i = 0; i < waypoint_names.size(); ++i)
        {
            const auto& wp_name = waypoint_names[i];
            RCLCPP_INFO(node_->get_logger(), "Sending request for waypoint %zu: %s", i+1, wp_name.c_str());

            auto request = std::make_shared<wp_map_tools::srv::GetWaypointByName::Request>();
            request->name = wp_name;

            auto future = client_->async_send_request(request);
            if (rclcpp::spin_until_future_complete(node_, future) != rclcpp::FutureReturnCode::SUCCESS)
            {
                RCLCPP_ERROR(node_->get_logger(), "Failed to call service for waypoint: %s", wp_name.c_str());
                return BT::NodeStatus::FAILURE;
            }

            auto response = future.get();
            RCLCPP_INFO(node_->get_logger(), "Received waypoint %zu: %s (%.2f, %.2f)",
                        i+1, response->name.c_str(),
                        response->pose.position.x,
                        response->pose.position.y);

            waypoint_poses.push_back(response->pose);
        }

        // 等待导航动作服务器上线
        while (!nav_client_->wait_for_action_server(std::chrono::seconds(1)))
        {
            if (!rclcpp::ok())
            {
                RCLCPP_ERROR(node_->get_logger(), "Interrupted while waiting for the action server. Exiting.");
                return BT::NodeStatus::FAILURE;
            }
            RCLCPP_INFO(node_->get_logger(), "Action server not available, waiting again...");
        }

        // 创建 NavigateThroughPoses 目标，将所有点按顺序加入
        auto goal_msg = NavigateThroughPoses::Goal();
        for (size_t i = 0; i < waypoint_poses.size(); ++i)
        {
            geometry_msgs::msg::PoseStamped pose_stamped;
            pose_stamped.header.frame_id = "map";
            pose_stamped.header.stamp = node_->get_clock()->now();
            pose_stamped.pose = waypoint_poses[i];
            goal_msg.poses.push_back(pose_stamped);
        }

        // 打印目标点信息
        std::stringstream ss;
        ss << "Sending NavigateThroughPoses goal with " << goal_msg.poses.size() << " points:";
        for (size_t i = 0; i < goal_msg.poses.size(); ++i) {
            ss << " [" << i+1 << "] (" << goal_msg.poses[i].pose.position.x << ", " << goal_msg.poses[i].pose.position.y << ")";
        }
        RCLCPP_INFO(node_->get_logger(), "%s", ss.str().c_str());

        // 发送导航目标
        auto goal_handle_future = nav_client_->async_send_goal(goal_msg);

        // 等待目标被接受
        if (rclcpp::spin_until_future_complete(node_, goal_handle_future) != rclcpp::FutureReturnCode::SUCCESS)
        {
            RCLCPP_ERROR(node_->get_logger(), "Failed to send navigation goal");
            return BT::NodeStatus::FAILURE;
        }

        auto goal_handle = goal_handle_future.get();
        if (!goal_handle)
        {
            RCLCPP_ERROR(node_->get_logger(), "Goal was rejected by the action server");
            return BT::NodeStatus::FAILURE;
        }

        // 等待导航结果
        auto nav_result_future = nav_client_->async_get_result(goal_handle);
        if (rclcpp::spin_until_future_complete(node_, nav_result_future) == rclcpp::FutureReturnCode::SUCCESS)
        {
            auto result = nav_result_future.get();
            if (result.code == rclcpp_action::ResultCode::SUCCEEDED)
            {
                RCLCPP_INFO(node_->get_logger(), "Navigation succeeded (passed through first 8 waypoints without stopping)");
                return BT::NodeStatus::SUCCESS;
            }
            else
            {
                RCLCPP_ERROR(node_->get_logger(), "Navigation failed");
                return BT::NodeStatus::FAILURE;
            }
        }
        else
        {
            RCLCPP_ERROR(node_->get_logger(), "Failed to get navigation result");
            return BT::NodeStatus::FAILURE;
        }
    }
};

}  // namespace behaviortree_nav

#endif