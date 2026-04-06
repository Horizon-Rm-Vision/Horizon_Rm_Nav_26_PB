// #include "behaviortree_cpp/bt_factory.h"
// #include "behaviortree_cpp/loggers/groot2_publisher.h"
// #include <iostream>
// #include "wp_map_tools/srv/get_waypoint_by_name.hpp"
// #include "wp_map_tools/msg/waypoint.hpp"
// #include <memory>
// #include "nav2_msgs/action/navigate_to_pose.hpp"
// #include "rclcpp/rclcpp.hpp"
// #include "rclcpp_action/rclcpp_action.hpp"
// #include "std_msgs/msg/string.hpp"

// using NavigationAction = nav2_msgs::action::NavigateToPose;

// // 通过名称获取航点信息并导航的行为树节点
// class GetWaypointByNameAndNavigate : public BT::SyncActionNode
// {
// private:
//     rclcpp::Node::SharedPtr node_;
//     rclcpp::Client<wp_map_tools::srv::GetWaypointByName>::SharedPtr client_;
//     rclcpp_action::Client<NavigationAction>::SharedPtr nav_client_;

// public:
//     GetWaypointByNameAndNavigate(const std::string& name, const BT::NodeConfiguration& config)
//         : BT::SyncActionNode(name, config)
//     {
//         node_ = rclcpp::Node::make_shared("get_waypoint_navigate_node");
//         client_ = node_->create_client<wp_map_tools::srv::GetWaypointByName>("waterplus/get_waypoint_name");
//         nav_client_ = rclcpp_action::create_client<NavigationAction>(node_, "red_standard_robot1/navigate_to_pose");
//     }

//     static BT::PortsList providedPorts()
//     {
//         return { BT::InputPort<std::string>("waypoint_name") };
//     }

//     BT::NodeStatus tick() override
//     {
//         // 从输入端口获取航点名称
//         std::string waypoint_name;
//         if (!getInput("waypoint_name", waypoint_name))
//         {
//             RCLCPP_ERROR(node_->get_logger(), "Missing required input [waypoint_name]");
//             return BT::NodeStatus::FAILURE;
//         }

//         // 等待服务可用
//         while (!client_->wait_for_service(std::chrono::seconds(1)))
//         {
//             if (!rclcpp::ok())
//             {
//                 RCLCPP_ERROR(node_->get_logger(), "Interrupted while waiting for the service. Exiting.");
//                 return BT::NodeStatus::FAILURE;
//             }
//             RCLCPP_INFO(node_->get_logger(), "Service not available, waiting again...");
//         }

//         // 调用服务获取航点信息
//         auto request = std::make_shared<wp_map_tools::srv::GetWaypointByName::Request>();
//         request->name = waypoint_name;

//         RCLCPP_INFO(node_->get_logger(), "Sending request for waypoint: %s", waypoint_name.c_str());
//         auto future = client_->async_send_request(request);

//         // 等待服务响应
//         if (rclcpp::spin_until_future_complete(node_, future) == rclcpp::FutureReturnCode::SUCCESS)
//         {
//             auto response = future.get();
//             RCLCPP_INFO(node_->get_logger(), "Received waypoint: name = %s (%.2f, %.2f)",
//                         response->name.c_str(),
//                         response->pose.position.x,
//                         response->pose.position.y);

//             // 等待导航动作服务器上线
//             while (!nav_client_->wait_for_action_server(std::chrono::seconds(1)))
//             {
//                 if (!rclcpp::ok())
//                 {
//                     RCLCPP_ERROR(node_->get_logger(), "Interrupted while waiting for the action server. Exiting.");
//                     return BT::NodeStatus::FAILURE;
//                 }
//                 RCLCPP_INFO(node_->get_logger(), "Action server not available, waiting again...");
//             }

//             // 创建导航目标
//             auto goal_msg = NavigationAction::Goal();
//             goal_msg.pose.header.frame_id = "map";
//             goal_msg.pose.header.stamp = node_->get_clock()->now();
//             goal_msg.pose.pose = response->pose;

//             // 发送导航目标
//             RCLCPP_INFO(node_->get_logger(), "Sending navigation goal to (%.2f, %.2f)",
//                         response->pose.position.x,
//                         response->pose.position.y);

//             auto goal_handle_future = nav_client_->async_send_goal(goal_msg);
            
//             // 等待目标被接受
//             if (rclcpp::spin_until_future_complete(node_, goal_handle_future) != rclcpp::FutureReturnCode::SUCCESS)
//             {
//                 RCLCPP_ERROR(node_->get_logger(), "Failed to send navigation goal");
//                 return BT::NodeStatus::FAILURE;
//             }

//             return BT::NodeStatus::SUCCESS;
//         }
//         else
//         {
//             RCLCPP_ERROR(node_->get_logger(), "Failed to call service get_waypoint_by_name");
//             return BT::NodeStatus::FAILURE;
//         }
//     }
// };
// class ifattack : public BT::ConditionNode
// {
//     private: rclcpp::Node::SharedPtr node_;
//     public:
//         ifattack(const std::string& name,const BT::NodeConfiguration& config)
//         :BT::ConditionNode(name ,config)
//         {
//             node_ = rclcpp::Node::make_shared("ifattack");
//         }
//         static BT::PortsList providedPorts()
//         {
//             return{
//                 BT::InputPort<int>("blood"),
//                 BT::InputPort<int>("bullets")
//             };
//         }
//         BT::NodeStatus tick() override
//         {
//             int blood,bullets;
//             if(!getInput("blood",blood))
//             {
//                 RCLCPP_ERROR(node_->get_logger(),"cant get input blood");
//             }
//             if(!getInput("bullets",bullets))
//             {
//                 RCLCPP_ERROR(node_->get_logger(),"cant get input bullets");
//             }
//             if(blood>300&&bullets>100)
//             {
//                 return BT::NodeStatus::SUCCESS;
//             }
//             else
//             {
//                 return BT::NodeStatus::FAILURE;
//             }
//         }

// };
// class ifGoHome : public BT::ConditionNode
// { 
//     private:
//         rclcpp::Node::SharedPtr node_;
//     public:
//         ifGoHome(const std::string& name,const BT::NodeConfiguration& config):BT::ConditionNode(name,config)
//         {
//             node_=rclcpp::Node::make_shared("ifGoHome");
//         }
//     static BT::PortsList providedPorts()
//     {
//         return{
//             BT::InputPort<int>("blood"),
//             BT::InputPort<int>("bullets")
//         };
//     }
//     BT::NodeStatus tick() override
//     {
//         int blood,bullets;
//         if(!getInput("blood",blood))
//         {
//             RCLCPP_ERROR(node_->get_logger(),"cant get input blood");
//         }
//         if(!getInput("bullets",bullets))
//         {
//             RCLCPP_ERROR(node_->get_logger(),"cant get input bullets");
//         }
//         if(blood<100||bullets<50)
//         {
//             return BT::NodeStatus::SUCCESS;
//         }
//         else
//         {
//             return BT::NodeStatus::FAILURE;
//         }
//     }
// };