#include <cmath>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "std_msgs/msg/float64.hpp"

class OdometryYawExtractor : public rclcpp::Node
{
public:
    OdometryYawExtractor()
        : Node("gimbalcontrol")
    {
        subscription_ = this->create_subscription<nav_msgs::msg::Odometry>(
            "/odometry", 10,
            std::bind(&OdometryYawExtractor::odomCallback, this, std::placeholders::_1));
        publisher_ = this->create_publisher<std_msgs::msg::Float64>("yaw_angle", 10);
        RCLCPP_INFO(this->get_logger(), "Subscribed to /odometry, extracting yaw angle.");
    }

private:
    void odomCallback(const nav_msgs::msg::Odometry::SharedPtr msg)
    {
        double x = msg->pose.pose.orientation.x;
        double y = msg->pose.pose.orientation.y;
        double z = msg->pose.pose.orientation.z;
        double w = msg->pose.pose.orientation.w;
        double siny_cosp = 2.0 * (w * z + x * y);
        double cosy_cosp = 1.0 - 2.0 * (y * y + z * z);
        double yaw_rad = std::atan2(siny_cosp, cosy_cosp);
        double yaw_deg = yaw_rad * 180.0 / M_PI;
        RCLCPP_INFO(this->get_logger(), "Yaw: %.6f rad (%.2f deg)", yaw_rad, yaw_deg);
        std_msgs::msg::Float64 yaw_msg;
        yaw_msg.data = yaw_deg;
        publisher_->publish(yaw_msg);
    }

    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr subscription_;
    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_;
};

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<OdometryYawExtractor>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}