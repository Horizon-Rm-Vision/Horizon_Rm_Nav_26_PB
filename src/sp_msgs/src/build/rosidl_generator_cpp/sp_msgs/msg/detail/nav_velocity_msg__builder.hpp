// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from sp_msgs:msg/NavVelocityMsg.idl
// generated code does not contain a copyright notice

#ifndef SP_MSGS__MSG__DETAIL__NAV_VELOCITY_MSG__BUILDER_HPP_
#define SP_MSGS__MSG__DETAIL__NAV_VELOCITY_MSG__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "sp_msgs/msg/detail/nav_velocity_msg__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace sp_msgs
{

namespace msg
{

namespace builder
{

class Init_NavVelocityMsg_wz
{
public:
  explicit Init_NavVelocityMsg_wz(::sp_msgs::msg::NavVelocityMsg & msg)
  : msg_(msg)
  {}
  ::sp_msgs::msg::NavVelocityMsg wz(::sp_msgs::msg::NavVelocityMsg::_wz_type arg)
  {
    msg_.wz = std::move(arg);
    return std::move(msg_);
  }

private:
  ::sp_msgs::msg::NavVelocityMsg msg_;
};

class Init_NavVelocityMsg_vy
{
public:
  explicit Init_NavVelocityMsg_vy(::sp_msgs::msg::NavVelocityMsg & msg)
  : msg_(msg)
  {}
  Init_NavVelocityMsg_wz vy(::sp_msgs::msg::NavVelocityMsg::_vy_type arg)
  {
    msg_.vy = std::move(arg);
    return Init_NavVelocityMsg_wz(msg_);
  }

private:
  ::sp_msgs::msg::NavVelocityMsg msg_;
};

class Init_NavVelocityMsg_vx
{
public:
  Init_NavVelocityMsg_vx()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_NavVelocityMsg_vy vx(::sp_msgs::msg::NavVelocityMsg::_vx_type arg)
  {
    msg_.vx = std::move(arg);
    return Init_NavVelocityMsg_vy(msg_);
  }

private:
  ::sp_msgs::msg::NavVelocityMsg msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::sp_msgs::msg::NavVelocityMsg>()
{
  return sp_msgs::msg::builder::Init_NavVelocityMsg_vx();
}

}  // namespace sp_msgs

#endif  // SP_MSGS__MSG__DETAIL__NAV_VELOCITY_MSG__BUILDER_HPP_
