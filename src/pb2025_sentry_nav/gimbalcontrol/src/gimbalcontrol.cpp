#include <cmath>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "std_msgs/msg/float64.hpp"
#include "sp_msgs/msg/nav_status_msg.hpp"
#include "example_interfaces/msg/float32.hpp"

class OdometryYawExtractor : public rclcpp::Node
{
public:
    int blood;
    int blood_old;

    OdometryYawExtractor()
        : Node("gimbalcontrol"), blood(0), blood_old(0), has_last_blood_sample_(false)
    {
        subscription_ = this->create_subscription<nav_msgs::msg::Odometry>(
            "/odometry", 10,
            std::bind(&OdometryYawExtractor::odomCallback, this, std::placeholders::_1));
        subscriber_ = this->create_subscription<sp_msgs::msg::NavStatusMsg>(
            "judge_data", 10,
            std::bind(&OdometryYawExtractor::topic_callback, this, std::placeholders::_1));
        publisher_ = this->create_publisher<std_msgs::msg::Float64>("yaw_angle", 10);
        cmd_spin_publisher_ = this->create_publisher<example_interfaces::msg::Float32>("cmd_spin", 10);
        RCLCPP_INFO(this->get_logger(), "Subscribed to /odometry, extracting yaw angle.");
    }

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
        double yaw_int = std::trunc(yaw_deg);
        std_msgs::msg::Float64 yaw_msg;
        yaw_msg.data = yaw_int;
        publisher_->publish(yaw_msg);
    }

    void topic_callback(const sp_msgs::msg::NavStatusMsg::SharedPtr msg){
        const rclcpp::Time now = this->now();
        blood = msg->current_hp;

        if (has_last_blood_sample_) {
            const double dt = (now - last_blood_time_).seconds();
            if (dt <= 2.0 && (blood - blood_old) > 50) {
                example_interfaces::msg::Float32 cmd_spin_msg;
                cmd_spin_msg.data = 50.0F;
                cmd_spin_publisher_->publish(cmd_spin_msg);
            }
        }

        blood_old = blood;
        last_blood_time_ = now;
        has_last_blood_sample_ = true;
    }

private:
    bool has_last_blood_sample_;
    rclcpp::Time last_blood_time_;
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr subscription_;
    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_;
    rclcpp::Subscription<sp_msgs::msg::NavStatusMsg>::SharedPtr subscriber_;
    rclcpp::Publisher<example_interfaces::msg::Float32>::SharedPtr cmd_spin_publisher_;
};

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<OdometryYawExtractor>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}