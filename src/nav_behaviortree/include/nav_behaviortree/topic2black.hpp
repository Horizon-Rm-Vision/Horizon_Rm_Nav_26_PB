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
#include "sp_msgs/sp_msgs/msg/nav_status_msg.hpp"
namespace behaviortree_nav {
class topic2black : public BT::SyncActionNode{
    public:
    topic2black(const std::string& name,const BT::NodeConfiguration& config)
    : BT::SyncActionNode(name ,config)
    {
        node_ = rclcpp::Node::make_shared("behaviortree_nav");
        subscriber_ = node_->create_subscription<sp_msgs::msg::NavStatusMsg>("judge_data",10,std::bind(&topic2black::topic_callback,this,std::placeholders::_1));
    }
    static BT::PortsList providedPorts(){
        return {
            BT::OutputPort<int>("blood"),
            BT::OutputPort<int>("bullets"),
            BT::OutputPort<int>("game_status"),
        };
    }
    void topic_callback(const sp_msgs::msg::NavStatusMsg::SharedPtr msg){
        int blood,bullets,game_status;
        blood = msg->blood;
        bullets = msg->bullet;
        game_status = msg->game_status;
        setOutput<int>("blood",blood);
        setOutput<int>("bullets", bullets);
        setOutput<int>("game_status", game_status);
        std::cout<<"topic2black: "<<blood<<" "<<bullets<<" "<<game_status<<std::endl;
    }
    BT::NodeStatus tick() override
        {
            rclcpp::spin_some(node_);
            return BT::NodeStatus::SUCCESS;
        }
private:
    rclcpp::Node::SharedPtr node_;
    rclcpp::Subscription<sp_msgs::msg::NavStatusMsg>::SharedPtr subscriber_;
};
}
#endif