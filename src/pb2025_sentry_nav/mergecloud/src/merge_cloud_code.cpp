#include <rclcpp/rclcpp.hpp>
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
#include <pcl/io/pcd_io.h>
#include <filesystem>

class MergeCloudNode : public rclcpp::Node
{
public:
  MergeCloudNode()
  : Node("merge_cloud_node")
  {
    this->declare_parameter<std::string>("cloud1_topic", "/odin1_/cloud_raw");
    this->declare_parameter<std::string>("cloud2_topic", "/livox/lidar");
    this->declare_parameter<std::string>("frame_id", "map");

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
    this->declare_parameter<bool>("save_pcd.pcd_save_en", false);
    this->declare_parameter<int>("save_pcd.interval", -1);

    this->get_parameter("cloud1_topic", cloud1_topic_);
    this->get_parameter("cloud2_topic", cloud2_topic_);
    this->get_parameter("frame_id", frame_id_);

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

    if (use_tf_) {
      tf_buffer_ = std::make_unique<tf2_ros::Buffer>(this->get_clock());
      tf_listener_ = std::make_unique<tf2_ros::TransformListener>(*tf_buffer_);
    }

    this->get_parameter("save_pcd.pcd_save_en", pcd_save_en_);
    this->get_parameter("save_pcd.interval", pcd_save_interval_);
    if (pcd_save_en_) {
      pcl_wait_save_.reset(new pcl::PointCloud<pcl::PointXYZI>);
      RCLCPP_INFO(this->get_logger(), "PCD save enabled, interval: %d scans", pcd_save_interval_);
    }

    // 订阅两个点云话题（缓存最新帧）
    cloud1_sub_ = this->create_subscription<sensor_msgs::msg::PointCloud2>(
      cloud1_topic_, 10,
      std::bind(&MergeCloudNode::cloud1Callback, this, std::placeholders::_1));
    cloud2_sub_ = this->create_subscription<sensor_msgs::msg::PointCloud2>(
      cloud2_topic_, 10,
      std::bind(&MergeCloudNode::cloud2Callback, this, std::placeholders::_1));

    // 发布合并后的点云
    merged_cloud_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>("merged_cloud", 10);

  }

  ~MergeCloudNode()
  {
    if (pcd_save_en_ && pcl_wait_save_ && !pcl_wait_save_->empty()) {
      pcd_index_++;
      std::string filepath = "PCD/scans_" + std::to_string(pcd_index_) + ".pcd";
      std::error_code ec;
      std::filesystem::create_directories("PCD", ec);
      pcl::PCDWriter pcd_writer;
      pcd_writer.writeBinary(filepath, *pcl_wait_save_);
      std::cout << "final scan saved to " << filepath << '\n';
    }
  }

private:
  void cloud1Callback(const sensor_msgs::msg::PointCloud2::ConstSharedPtr& msg)
  {
    {
      std::lock_guard<std::mutex> lock(latest_mutex_);
      latest_cloud1_ = msg;
    }
    mergeAndPublish();
  }

  void cloud2Callback(const sensor_msgs::msg::PointCloud2::ConstSharedPtr& msg)
  {
    {
      std::lock_guard<std::mutex> lock(latest_mutex_);
      latest_cloud2_ = msg;
    }
    mergeAndPublish();
  }

  void mergeAndPublish()
  {
    sensor_msgs::msg::PointCloud2::ConstSharedPtr cloud1_msg;
    sensor_msgs::msg::PointCloud2::ConstSharedPtr cloud2_msg;
    {
      std::lock_guard<std::mutex> lock(latest_mutex_);
      cloud1_msg = latest_cloud1_;
      cloud2_msg = latest_cloud2_;
    }

    if (!cloud1_msg && !cloud2_msg) {
      return;
    }

    // cloud1 字段为 x,y,z,rgb，cloud2 字段为 x,y,z,intensity
    // 统一转为 PointXYZI，只在源消息时间戳变化时才重新反序列化
    rclcpp::Time stamp1 = cloud1_msg ? rclcpp::Time(cloud1_msg->header.stamp)
                                     : rclcpp::Time(0, 0, RCL_ROS_TIME);
    rclcpp::Time stamp2 = cloud2_msg ? rclcpp::Time(cloud2_msg->header.stamp)
                                     : rclcpp::Time(0, 0, RCL_ROS_TIME);
    if (cloud1_msg && stamp1 != cached_cloud1_stamp_) {
      cached_cloud1_.reset(new pcl::PointCloud<pcl::PointXYZI>);
      pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud1_rgb(new pcl::PointCloud<pcl::PointXYZRGB>);
      pcl::fromROSMsg(*cloud1_msg, *cloud1_rgb);
      cached_cloud1_->resize(cloud1_rgb->size());
      for (size_t i = 0; i < cloud1_rgb->size(); ++i) {
        cached_cloud1_->points[i].x = cloud1_rgb->points[i].x;
        cached_cloud1_->points[i].y = cloud1_rgb->points[i].y;
        cached_cloud1_->points[i].z = cloud1_rgb->points[i].z;
        cached_cloud1_->points[i].intensity = 0.299f * cloud1_rgb->points[i].r
                                            + 0.587f * cloud1_rgb->points[i].g
                                            + 0.114f * cloud1_rgb->points[i].b;
      }
      cached_cloud1_stamp_ = stamp1;
    }
    if (cloud2_msg && stamp2 != cached_cloud2_stamp_) {
      cached_cloud2_.reset(new pcl::PointCloud<pcl::PointXYZI>);
      pcl::fromROSMsg(*cloud2_msg, *cached_cloud2_);
      cached_cloud2_stamp_ = stamp2;
    }

    if (!cached_cloud1_ && !cached_cloud2_)
      return;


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

    if (use_tf_ && cloud2_msg) {
      geometry_msgs::msg::TransformStamped tf;
      try {
        tf = tf_buffer_->lookupTransform(tf_target_frame_, tf_source_frame_,
                                        rclcpp::Time(cloud2_msg->header.stamp));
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
    if (cached_cloud1_) {
      pcl::transformPointCloud(*cached_cloud1_, *cloud1_transformed, transform1);
    }
    if (cached_cloud2_) {
      pcl::transformPointCloud(*cached_cloud2_, *cloud2_transformed, transform2);
    }

    // 合并点云
    pcl::PointCloud<pcl::PointXYZI>::Ptr merged_cloud(new pcl::PointCloud<pcl::PointXYZI>);
    *merged_cloud = *cloud1_transformed + *cloud2_transformed;
    
    // 发布合并后的点云
    sensor_msgs::msg::PointCloud2 merged_msg;
    pcl::toROSMsg(*merged_cloud, merged_msg);
    merged_msg.header.frame_id = frame_id_;
    merged_msg.header.stamp = this->now();
    merged_cloud_pub_->publish(merged_msg);

    // 保存 PCD（仿照 point_lio：累积多帧 → 按间隔保存 → 递增编号）
    if (pcd_save_en_) {
      *pcl_wait_save_ += *merged_cloud;
      scan_wait_num_++;
      if (!pcl_wait_save_->empty() && pcd_save_interval_ > 0
          && scan_wait_num_ >= pcd_save_interval_) {
        pcd_index_++;
        std::string filepath = "PCD/scans_" + std::to_string(pcd_index_) + ".pcd";
        std::error_code ec;
        std::filesystem::create_directories("PCD", ec);
        pcl::PCDWriter pcd_writer;
        pcd_writer.writeBinary(filepath, *pcl_wait_save_);
        std::cout << "current scan saved to " << filepath << '\n';
        pcl_wait_save_->clear();
        scan_wait_num_ = 0;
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
  rclcpp::Subscription<sensor_msgs::msg::PointCloud2>::SharedPtr cloud2_sub_;

  // 发布器
  rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr merged_cloud_pub_;

  std::string cloud1_topic_;
  std::string cloud2_topic_;
  std::string frame_id_;

  std::mutex latest_mutex_;
  sensor_msgs::msg::PointCloud2::ConstSharedPtr latest_cloud1_;
  sensor_msgs::msg::PointCloud2::ConstSharedPtr latest_cloud2_;

  // 缓存已转换的 PCL 点云，只在源消息变化时重新反序列化，减少高频堆分配
  pcl::PointCloud<pcl::PointXYZI>::Ptr cached_cloud1_;
  pcl::PointCloud<pcl::PointXYZI>::Ptr cached_cloud2_;
  rclcpp::Time cached_cloud1_stamp_{0, 0, RCL_ROS_TIME};
  rclcpp::Time cached_cloud2_stamp_{0, 0, RCL_ROS_TIME};

  // 变换参数（欧拉角 + 平移
  // 注意两个topic对应的变换矩阵的不同
  double roll1_ = 0.0, pitch1_ = 0.0, yaw1_ = 0.0; // cloud1 的欧拉角（弧度）
  double tx1_ = 0.0, ty1_ = 0.0, tz1_ = 0.0;       // cloud1 的平移（米）

  double roll2_ = 0.0, pitch2_ = 0.0, yaw2_ = 0.0; // cloud2 的欧拉角（弧度）
  double tx2_ = 0.0, ty2_ = 0.0, tz2_ = 0.0;       // cloud2 的平移（米）

  bool use_tf_ = true;
  std::string tf_source_frame_;
  std::string tf_target_frame_;
  std::unique_ptr<tf2_ros::Buffer> tf_buffer_;
  std::unique_ptr<tf2_ros::TransformListener> tf_listener_;

  // PCD 保存（仿照 point_lio）
  bool pcd_save_en_ = false;
  int pcd_save_interval_ = -1;
  int pcd_index_ = 0;
  int scan_wait_num_ = 0;
  pcl::PointCloud<pcl::PointXYZI>::Ptr pcl_wait_save_;
};

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MergeCloudNode>());
  rclcpp::shutdown();
  return 0;
}
