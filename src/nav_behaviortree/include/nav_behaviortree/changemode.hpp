#ifndef CHANGEMODE_HPP
#define CHANGEMODE_HPP

#include "behaviortree_cpp/bt_factory.h"
#include "behaviortree_cpp/loggers/groot2_publisher.h"
#include <iostream>
#include <memory>
#include <chrono>
#include "nav2_msgs/action/navigate_to_pose.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "std_msgs/msg/string.hpp"
#include "std_msgs/msg/int8.hpp"

using namespace std::chrono_literals;

namespace behaviortree_nav
{

class changeMode : public BT::StatefulActionNode
{
public:
    changeMode(const std::string& name, const BT::NodeConfiguration& config)
        : BT::StatefulActionNode(name, config)
    {
        // 仍然在内部创建节点（会产生重复节点警告，可考虑改用 blackboard 传入）
        node_ = rclcpp::Node::make_shared("behaviortree_nav");
        publisher_ = node_->create_publisher<std_msgs::msg::Int8>("form", 10);
    }

    static BT::PortsList providedPorts()
    {
        return {
            BT::InputPort<int>("form")   // 只保留 form 输入端口
        };
    }

    // 节点第一次 tick 时调用
    BT::NodeStatus onStart() override
    {
        // 读取 form 参数
        if (!getInput<int>("form", form_value_))
        {
            RCLCPP_ERROR(node_->get_logger(), "Missing required input 'form'");
            return BT::NodeStatus::FAILURE;
        }

        // 记录结束时间（当前时间 + 30秒）
        end_time_ = std::chrono::steady_clock::now() + 2s;

        // 立即发布第一条消息
        publishForm();

        // 返回 RUNNING，表示动作进行中
        return BT::NodeStatus::RUNNING;
    }

    // 在 RUNNING 状态下每个 tick 调用
    BT::NodeStatus onRunning() override
    {
        // 检查是否达到 2 秒
        if (std::chrono::steady_clock::now() >= end_time_)
        {
            // 持续时间结束，成功完成
            return BT::NodeStatus::SUCCESS;
        }

        // 可选：每个 tick 都重新发布一次，以保持消息活跃
        publishForm();

        return BT::NodeStatus::RUNNING;
    }

    // 当节点被中断（如父节点停止它）时调用
    void onHalted() override
    {
        RCLCPP_INFO(node_->get_logger(), "changeMode halted");
        // 可在此进行清理，比如发布一个停止信号（如果需要）
    }

private:
    void publishForm()
    {
        auto msg = std_msgs::msg::Int8();
        msg.data = form_value_;
        publisher_->publish(msg);
        RCLCPP_INFO(node_->get_logger(), "Published form: %d", form_value_);
    }

    rclcpp::Node::SharedPtr node_;
    rclcpp::Publisher<std_msgs::msg::Int8>::SharedPtr publisher_;
    int form_value_;
    std::chrono::steady_clock::time_point end_time_;
};

}  // namespace behaviortree_nav

#endif