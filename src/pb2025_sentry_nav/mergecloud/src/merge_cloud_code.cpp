#include <rclcpp/rclcpp.hpp>
#include <livox_ros_driver2/msg/custom_msg.hpp>
#include <livox_ros_driver2/msg/custom_point.hpp>
#include <sensor_msgs/msg/point_cloud2.hpp>
#include <sensor_msgs/point_cloud2_iterator.hpp>
#include <string>
#include <cmath>
#include <limits>
#include <mutex>
#include <pcl/point_types.h>
#include <pcl/point_cloud.h>
#include <pcl_conversions/pcl_conversions.h>
#include <pcl/common/transforms.h>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <Eigen/Dense> // 用于构建变换矩阵

class MergeCloudNode : public rclcpp::Node
{
public:
  using CustomMsg = livox_ros_driver2::msg::CustomMsg;
  using CustomPoint = livox_ros_driver2::msg::CustomPoint;

  MergeCloudNode()
  : Node("merge_cloud_node"),
    tf_buffer_(this->get_clock()),
    tf_listener_(tf_buffer_)
  {
    this->declare_parameter<std::string>("cloud1_topic", "/odin1_/cloud_raw");
    this->declare_parameter<std::string>("cloud2_topic", "/livox/lidar");
    this->declare_parameter<std::string>("frame_id", "map");
    this->declare_parameter<double>("publish_rate_hz", 10.0);

    this->declare_parameter<double>("roll1", 0.0);
    this->declare_parameter<double>("pitch1", 0.0);
    this->declare_parameter<double>("yaw1", 0.0);
    this->declare_parameter<double>("tx1", 0.0);
    this->declare_parameter<double>("ty1", 0.0);
    this->declare_parameter<double>("tz1", 0.0);

    this->declare_parameter<double>("roll2", 0.0);
    this->declare_parameter<double>("pitch2", 0.0);
    this->declare_parameter<double>("yaw2", 0.0);
    this->declare_parameter<double>("tx2", 0.0);
    this->declare_parameter<double>("ty2", 0.0);
    this->declare_parameter<double>("tz2", 0.0);

    this->declare_parameter<bool>("use_tf", false);
    this->declare_parameter<std::string>("tf_source_frame", "front_odin1");
    this->declare_parameter<std::string>("tf_target_frame", "odin1");

    this->get_parameter("cloud1_topic", cloud1_topic_);
    this->get_parameter("cloud2_topic", cloud2_topic_);
    this->get_parameter("frame_id", frame_id_);
    this->get_parameter("publish_rate_hz", publish_rate_hz_);

    this->get_parameter("roll1", roll1_);
    this->get_parameter("pitch1", pitch1_);
    this->get_parameter("yaw1", yaw1_);
    this->get_parameter("tx1", tx1_);
    this->get_parameter("ty1", ty1_);
    this->get_parameter("tz1", tz1_);

    this->get_parameter("roll2", roll2_);
    this->get_parameter("pitch2", pitch2_);
    this->get_parameter("yaw2", yaw2_);
    this->get_parameter("tx2", tx2_);
    this->get_parameter("ty2", ty2_);
    this->get_parameter("tz2", tz2_);

    this->get_parameter("use_tf", use_tf_);
    this->get_parameter("tf_source_frame", tf_source_frame_);
    this->get_parameter("tf_target_frame", tf_target_frame_);

    // 订阅两个点云话题（缓存最新帧）
    cloud1_sub_ = this->create_subscription<sensor_msgs::msg::PointCloud2>(
      cloud1_topic_, 10,
      std::bind(&MergeCloudNode::cloud1Callback, this, std::placeholders::_1));
    cloud2_sub_ = this->create_subscription<CustomMsg>(
      cloud2_topic_, 10,
      std::bind(&MergeCloudNode::cloud2Callback, this, std::placeholders::_1));

    // 发布合并后的点云
    merged_cloud_pub_ = this->create_publisher<CustomMsg>("merged_cloud", 10);
    merged_cloud_vis_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>("merged_cloud_vis", 10);

    const auto period = std::chrono::duration<double>(1.0 / std::max(0.1, publish_rate_hz_));
    merge_timer_ = this->create_wall_timer(
      std::chrono::duration_cast<std::chrono::nanoseconds>(period),
      std::bind(&MergeCloudNode::mergeAndPublish, this));
  }

private:
  void cloud1Callback(const sensor_msgs::msg::PointCloud2::ConstSharedPtr& msg)
  {
    std::lock_guard<std::mutex> lock(latest_mutex_);
    latest_cloud1_ = msg;
  }

  void cloud2Callback(const CustomMsg::ConstSharedPtr& msg)
  {
    std::lock_guard<std::mutex> lock(latest_mutex_);
    latest_cloud2_ = msg;
  }

  void mergeAndPublish()
  {
    sensor_msgs::msg::PointCloud2::ConstSharedPtr cloud1_msg;
    CustomMsg::ConstSharedPtr cloud2_msg;
    {
      std::lock_guard<std::mutex> lock(latest_mutex_);
      cloud1_msg = latest_cloud1_;
      cloud2_msg = latest_cloud2_;
    }

    if (!cloud1_msg || !cloud2_msg) {
      return;
    }

    // 将输入消息转换为 PCL 点云
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud1(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud2(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::fromROSMsg(*cloud1_msg, *cloud1);
    customMsgToPCL(cloud2_msg, *cloud2);


    // 定义变换矩阵
    Eigen::Matrix4f transform1 = Eigen::Matrix4f::Identity(); // cloud1 的变换矩阵
    Eigen::Matrix4f transform2 = Eigen::Matrix4f::Identity(); // cloud2 的变换矩阵

    // 设置 cloud1 的变换矩阵（欧拉角 + 平移）
    setTransformMatrix(transform1, static_cast<float>(roll1_), static_cast<float>(pitch1_), static_cast<float>(yaw1_), static_cast<float>(tx1_), static_cast<float>(ty1_), static_cast<float>(tz1_));

    // 设置 cloud2 的变换矩阵（动态位姿 × 静态外参）
    Eigen::Matrix4f transform2_static = Eigen::Matrix4f::Identity();
    setTransformMatrix(transform2_static,
                       static_cast<float>(roll2_), static_cast<float>(pitch2_), static_cast<float>(yaw2_),
                       static_cast<float>(tx2_), static_cast<float>(ty2_), static_cast<float>(tz2_));

    if (use_tf_) {
      geometry_msgs::msg::TransformStamped tf;
      try {
        tf = tf_buffer_.lookupTransform(tf_target_frame_, tf_source_frame_, tf2::TimePointZero);
      } catch (const tf2::TransformException& ex) {
        RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(), 2000,
                             "TF lookup failed (%s -> %s): %s",
                             tf_source_frame_.c_str(), tf_target_frame_.c_str(), ex.what());
        return;
      }
      const Eigen::Matrix4f dynamic_pose = transformStampedToMatrix(tf);
      transform2 = dynamic_pose * transform2_static;
    } else {
      transform2 = transform2_static;
    }

    // 对点云进行坐标变换
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud1_transformed(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud2_transformed(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::transformPointCloud(*cloud1, *cloud1_transformed, transform1);
    pcl::transformPointCloud(*cloud2, *cloud2_transformed, transform2);

    // 合并点云
    pcl::PointCloud<pcl::PointXYZI>::Ptr merged_cloud(new pcl::PointCloud<pcl::PointXYZI>);
    *merged_cloud = *cloud1_transformed + *cloud2_transformed;
    
    // 将 PCL 点云转换为 Livox CustomMsg
    CustomMsg merged_msg;
    merged_msg.header.frame_id = frame_id_; // 设置坐标系
    merged_msg.header.stamp = this->now();
    merged_msg.timebase = cloud2_msg->timebase;
    merged_msg.lidar_id = 0;
    merged_msg.points.reserve(merged_cloud->size());

    std::vector<uint8_t> cloud1_reflectivity;
    std::vector<uint32_t> cloud1_offset_time;
    extractCloud1Meta(*cloud1_msg, cloud1_reflectivity, cloud1_offset_time);

    auto addPointsFromCloud = [&merged_msg](
      const pcl::PointCloud<pcl::PointXYZI>::Ptr& cloud_src,
      const std::vector<uint8_t>& reflectivity,
      const std::vector<uint32_t>& offset_time) {
      size_t idx = 0;
      for (const auto& pt : cloud_src->points) {
        CustomPoint cp;
        cp.x = pt.x;
        cp.y = pt.y;
        cp.z = pt.z;
        if (idx < reflectivity.size()) {
          cp.reflectivity = reflectivity[idx];
        } else {
          cp.reflectivity = 0;
        }
        if (idx < offset_time.size()) {
          cp.offset_time = offset_time[idx];
        } else {
          cp.offset_time = 0;
        }
        cp.tag = 0;
        merged_msg.points.push_back(cp);
        ++idx;
      }
    };

    auto addPointsFromCustomMsg = [&merged_msg](const pcl::PointCloud<pcl::PointXYZI>::Ptr& cloud_src,
                                                const CustomMsg& src_msg) {
      size_t idx = 0;
      for (const auto& pt : cloud_src->points) {
        CustomPoint cp;
        cp.x = pt.x;
        cp.y = pt.y;
        cp.z = pt.z;
        if (idx < src_msg.points.size()) {
          cp.reflectivity = src_msg.points[idx].reflectivity;
          cp.offset_time = src_msg.points[idx].offset_time;
          cp.tag = src_msg.points[idx].tag;
        } else {
          cp.reflectivity = 0;
          cp.offset_time = 0;
          cp.tag = 0;
        }
        merged_msg.points.push_back(cp);
        ++idx;
      }
    };

    addPointsFromCloud(cloud1_transformed, cloud1_reflectivity, cloud1_offset_time);
    addPointsFromCustomMsg(cloud2_transformed, *cloud2_msg);
    merged_msg.point_num = merged_msg.points.size();

    // 发布合并后的点云
    merged_cloud_pub_->publish(merged_msg);
    sensor_msgs::msg::PointCloud2 merged_vis_msg;
    pcl::toROSMsg(*merged_cloud, merged_vis_msg);
    merged_vis_msg.header.frame_id = frame_id_;
    merged_vis_msg.header.stamp = merged_msg.header.stamp;
    merged_cloud_vis_pub_->publish(merged_vis_msg);
    // RCLCPP_INFO(this->get_logger(), "Published merged cloud with %zu points.", merged_cloud->size());
  }

  // 将 CustomMsg 转换为 pcl::PointCloud<pcl::PointXYZI>
  void customMsgToPCL(const CustomMsg::ConstSharedPtr& msg,
                      pcl::PointCloud<pcl::PointXYZI>& cloud)
  {
    cloud.clear();
    cloud.reserve(msg->points.size());
    for (const auto& pt : msg->points) {
      pcl::PointXYZI p;
      p.x = pt.x;
      p.y = pt.y;
      p.z = pt.z;
      p.intensity = static_cast<float>(pt.reflectivity);
      cloud.push_back(p);
    }
  }

  bool hasField(const sensor_msgs::msg::PointCloud2& msg, const std::string& name) const
  {
    for (const auto& field : msg.fields) {
      if (field.name == name) {
        return true;
      }
    }
    return false;
  }

  void extractCloud1Meta(const sensor_msgs::msg::PointCloud2& msg,
                         std::vector<uint8_t>& reflectivity,
                         std::vector<uint32_t>& offset_time)
  {
    const size_t count = static_cast<size_t>(msg.width) * static_cast<size_t>(msg.height);
    reflectivity.assign(count, 0);
    offset_time.assign(count, 0);

    const bool has_intensity = hasField(msg, "intensity");
    const bool has_offset_time = hasField(msg, "offset_time");

    if (has_intensity) {
      sensor_msgs::PointCloud2ConstIterator<uint8_t> it_intensity(msg, "intensity");
      for (size_t i = 0; i < count; ++i, ++it_intensity) {
        reflectivity[i] = *it_intensity;
      }
    }

    if (has_offset_time) {
      sensor_msgs::PointCloud2ConstIterator<float> it_offset_time(msg, "offset_time");
      for (size_t i = 0; i < count; ++i, ++it_offset_time) {
        const double raw = static_cast<double>(*it_offset_time);
        const double raw_ns = raw * 1e9;
        const double clamped = std::max(0.0, std::min(raw_ns, static_cast<double>(std::numeric_limits<uint32_t>::max())));
        offset_time[i] = static_cast<uint32_t>(std::llround(clamped));
      }
    }
  }

  // 设置变换矩阵（欧拉角 + 平移）
  void setTransformMatrix(Eigen::Matrix4f& transform, float roll, float pitch, float yaw, float tx, float ty, float tz)
  {
    // 计算旋转矩阵
    Eigen::AngleAxisf rollAngle(roll, Eigen::Vector3f::UnitX());
    Eigen::AngleAxisf pitchAngle(pitch, Eigen::Vector3f::UnitY());
    Eigen::AngleAxisf yawAngle(yaw, Eigen::Vector3f::UnitZ());

    Eigen::Quaternion<float> q = yawAngle * pitchAngle * rollAngle;
    Eigen::Matrix3f rotationMatrix = q.matrix();

    // 设置变换矩阵的旋转部分
    transform.block<3, 3>(0, 0) = rotationMatrix;

    // 设置变换矩阵的平移部分
    transform(0, 3) = tx;
    transform(1, 3) = ty;
    transform(2, 3) = tz;
  }

  Eigen::Matrix4f transformStampedToMatrix(const geometry_msgs::msg::TransformStamped& tf) const
  {
    Eigen::Matrix4f out = Eigen::Matrix4f::Identity();
    const auto& t = tf.transform.translation;
    const auto& r = tf.transform.rotation;
    Eigen::Quaternionf q(static_cast<float>(r.w), static_cast<float>(r.x),
                         static_cast<float>(r.y), static_cast<float>(r.z));
    out.block<3, 3>(0, 0) = q.normalized().toRotationMatrix();
    out(0, 3) = static_cast<float>(t.x);
    out(1, 3) = static_cast<float>(t.y);
    out(2, 3) = static_cast<float>(t.z);
    return out;
  }

  // 订阅器
  rclcpp::Subscription<sensor_msgs::msg::PointCloud2>::SharedPtr cloud1_sub_;
  rclcpp::Subscription<CustomMsg>::SharedPtr cloud2_sub_;

  // 定时融合
  rclcpp::TimerBase::SharedPtr merge_timer_;

  // 发布器
  rclcpp::Publisher<CustomMsg>::SharedPtr merged_cloud_pub_;
  rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr merged_cloud_vis_pub_;

  std::string cloud1_topic_;
  std::string cloud2_topic_;
  std::string frame_id_;
  double publish_rate_hz_ = 10.0;

  std::mutex latest_mutex_;
  sensor_msgs::msg::PointCloud2::ConstSharedPtr latest_cloud1_;
  CustomMsg::ConstSharedPtr latest_cloud2_;

  // 变换参数（欧拉角 + 平移
  // 注意两个topic对应的变换矩阵的不同
  double roll1_ = 0.0, pitch1_ = 0.0, yaw1_ = 0.0; // cloud1 的欧拉角（弧度）
  double tx1_ = 0.0, ty1_ = 0.0, tz1_ = 0.0;       // cloud1 的平移（米）

  double roll2_ = 0.0, pitch2_ = 0.0, yaw2_ = 0.0; // cloud2 的欧拉角（弧度）
  double tx2_ = 0.0, ty2_ = 0.0, tz2_ = 0.0;       // cloud2 的平移（米）

  bool use_tf_ = true;
  std::string tf_source_frame_;
  std::string tf_target_frame_;
  tf2_ros::Buffer tf_buffer_;
  tf2_ros::TransformListener tf_listener_;
};

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MergeCloudNode>());
  rclcpp::shutdown();
  return 0;
}
