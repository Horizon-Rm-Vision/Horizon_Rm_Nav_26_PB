#ifndef topic2black_HPP
#define topic2black_HPP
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
#include "std_msgs/msg/float64.hpp"
#include "sp_msgs/msg/nav_status_msg.hpp"
namespace behaviortree_nav {
class topic2black : public BT::SyncActionNode{
    public:
    float yaw=0.0f;
    topic2black(const std::string& name,const BT::NodeConfiguration& config)
    : BT::SyncActionNode(name ,config)
    {
        node_ = rclcpp::Node::make_shared("behaviortree_nav");
        subscriber1_ = node_->create_subscription<std_msgs::msg::Float64>("yaw_angle",10,std::bind(&topic2black::yaw_callback,this,std::placeholders::_1));
        subscriber_ = node_->create_subscription<sp_msgs::msg::NavStatusMsg>("judge_data",10,std::bind(&topic2black::topic_callback,this,std::placeholders::_1));
    }
    static BT::PortsList providedPorts(){
        return {
            BT::OutputPort<int>("game_progress"),
            BT::OutputPort<int>("stage_remain_time"),
            BT::OutputPort<int>("current_hp"),
            BT::OutputPort<int>("ally_outpost_hp"),
            BT::OutputPort<int>("state"),
            BT::OutputPort<int>("energy_state"),
            BT::OutputPort<float>("yaw"),
            BT::OutputPort<int>("bullets")
        };
    }
    void yaw_callback(const std_msgs::msg::Float64::SharedPtr msg){
        yaw = msg->data;
        // setOutput<float>("yaw",yaw);
        std::cout<<"yaw: "<<yaw<<std::endl;
    }
    void topic_callback(const sp_msgs::msg::NavStatusMsg::SharedPtr msg){
        int game_progress,stage_remain_time,current_hp,ally_outpost_hp,state,energy_state,bullets;
        game_progress = msg->game_progress;
        stage_remain_time = msg->stage_remain_time;
        current_hp = msg->current_hp;
        ally_outpost_hp =msg->ally_outpost_hp;
        state = msg->state;
        energy_state = msg->energy_state;
        bullets = msg->bullets;
        setOutput<int>("game_progress",game_progress);
        setOutput<int>("stage_remain_time", stage_remain_time);
        setOutput<int>("current_hp", current_hp);
        setOutput<int>("ally_outpost_hp",ally_outpost_hp);
        setOutput<int>("state",state);
        setOutput<int>("energy_state",energy_state);
        setOutput<int>("bullets",bullets);
        std::cout<<"topic2black: "<<game_progress<<" "<<stage_remain_time<<" "<<current_hp<<" "<<ally_outpost_hp<<" "<<std::endl;
        std::cout<<state<<" "<<energy_state<<" "<<bullets<<" "<<yaw<<std::endl;
    }
    BT::NodeStatus tick() override
        {
            rclcpp::spin_some(node_);
            setOutput<float>("yaw",yaw);
            return BT::NodeStatus::SUCCESS;
        }
private:
    rclcpp::Node::SharedPtr node_;
    rclcpp::Subscription<sp_msgs::msg::NavStatusMsg>::SharedPtr subscriber_;
    rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr subscriber1_;
};
}
#endif