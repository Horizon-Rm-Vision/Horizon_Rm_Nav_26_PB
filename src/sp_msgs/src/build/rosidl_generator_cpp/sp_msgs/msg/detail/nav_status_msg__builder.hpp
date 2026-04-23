// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from sp_msgs:msg/NavStatusMsg.idl
// generated code does not contain a copyright notice

#ifndef SP_MSGS__MSG__DETAIL__NAV_STATUS_MSG__BUILDER_HPP_
#define SP_MSGS__MSG__DETAIL__NAV_STATUS_MSG__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "sp_msgs/msg/detail/nav_status_msg__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace sp_msgs
{

namespace msg
{

namespace builder
{

class Init_NavStatusMsg_energy_state
{
public:
  explicit Init_NavStatusMsg_energy_state(::sp_msgs::msg::NavStatusMsg & msg)
  : msg_(msg)
  {}
  ::sp_msgs::msg::NavStatusMsg energy_state(::sp_msgs::msg::NavStatusMsg::_energy_state_type arg)
  {
    msg_.energy_state = std::move(arg);
    return std::move(msg_);
  }

private:
  ::sp_msgs::msg::NavStatusMsg msg_;
};

class Init_NavStatusMsg_state
{
public:
  explicit Init_NavStatusMsg_state(::sp_msgs::msg::NavStatusMsg & msg)
  : msg_(msg)
  {}
  Init_NavStatusMsg_energy_state state(::sp_msgs::msg::NavStatusMsg::_state_type arg)
  {
    msg_.state = std::move(arg);
    return Init_NavStatusMsg_energy_state(msg_);
  }

private:
  ::sp_msgs::msg::NavStatusMsg msg_;
};

class Init_NavStatusMsg_angle
{
public:
  explicit Init_NavStatusMsg_angle(::sp_msgs::msg::NavStatusMsg & msg)
  : msg_(msg)
  {}
  Init_NavStatusMsg_state angle(::sp_msgs::msg::NavStatusMsg::_angle_type arg)
  {
    msg_.angle = std::move(arg);
    return Init_NavStatusMsg_state(msg_);
  }

private:
  ::sp_msgs::msg::NavStatusMsg msg_;
};

class Init_NavStatusMsg_bullets
{
public:
  explicit Init_NavStatusMsg_bullets(::sp_msgs::msg::NavStatusMsg & msg)
  : msg_(msg)
  {}
  Init_NavStatusMsg_angle bullets(::sp_msgs::msg::NavStatusMsg::_bullets_type arg)
  {
    msg_.bullets = std::move(arg);
    return Init_NavStatusMsg_angle(msg_);
  }

private:
  ::sp_msgs::msg::NavStatusMsg msg_;
};

class Init_NavStatusMsg_y
{
public:
  explicit Init_NavStatusMsg_y(::sp_msgs::msg::NavStatusMsg & msg)
  : msg_(msg)
  {}
  Init_NavStatusMsg_bullets y(::sp_msgs::msg::NavStatusMsg::_y_type arg)
  {
    msg_.y = std::move(arg);
    return Init_NavStatusMsg_bullets(msg_);
  }

private:
  ::sp_msgs::msg::NavStatusMsg msg_;
};

class Init_NavStatusMsg_x
{
public:
  explicit Init_NavStatusMsg_x(::sp_msgs::msg::NavStatusMsg & msg)
  : msg_(msg)
  {}
  Init_NavStatusMsg_y x(::sp_msgs::msg::NavStatusMsg::_x_type arg)
  {
    msg_.x = std::move(arg);
    return Init_NavStatusMsg_y(msg_);
  }

private:
  ::sp_msgs::msg::NavStatusMsg msg_;
};

class Init_NavStatusMsg_ally_outpost_hp
{
public:
  explicit Init_NavStatusMsg_ally_outpost_hp(::sp_msgs::msg::NavStatusMsg & msg)
  : msg_(msg)
  {}
  Init_NavStatusMsg_x ally_outpost_hp(::sp_msgs::msg::NavStatusMsg::_ally_outpost_hp_type arg)
  {
    msg_.ally_outpost_hp = std::move(arg);
    return Init_NavStatusMsg_x(msg_);
  }

private:
  ::sp_msgs::msg::NavStatusMsg msg_;
};

class Init_NavStatusMsg_current_hp
{
public:
  explicit Init_NavStatusMsg_current_hp(::sp_msgs::msg::NavStatusMsg & msg)
  : msg_(msg)
  {}
  Init_NavStatusMsg_ally_outpost_hp current_hp(::sp_msgs::msg::NavStatusMsg::_current_hp_type arg)
  {
    msg_.current_hp = std::move(arg);
    return Init_NavStatusMsg_ally_outpost_hp(msg_);
  }

private:
  ::sp_msgs::msg::NavStatusMsg msg_;
};

class Init_NavStatusMsg_stage_remain_time
{
public:
  explicit Init_NavStatusMsg_stage_remain_time(::sp_msgs::msg::NavStatusMsg & msg)
  : msg_(msg)
  {}
  Init_NavStatusMsg_current_hp stage_remain_time(::sp_msgs::msg::NavStatusMsg::_stage_remain_time_type arg)
  {
    msg_.stage_remain_time = std::move(arg);
    return Init_NavStatusMsg_current_hp(msg_);
  }

private:
  ::sp_msgs::msg::NavStatusMsg msg_;
};

class Init_NavStatusMsg_game_progress
{
public:
  Init_NavStatusMsg_game_progress()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_NavStatusMsg_stage_remain_time game_progress(::sp_msgs::msg::NavStatusMsg::_game_progress_type arg)
  {
    msg_.game_progress = std::move(arg);
    return Init_NavStatusMsg_stage_remain_time(msg_);
  }

private:
  ::sp_msgs::msg::NavStatusMsg msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::sp_msgs::msg::NavStatusMsg>()
{
  return sp_msgs::msg::builder::Init_NavStatusMsg_game_progress();
}

}  // namespace sp_msgs

#endif  // SP_MSGS__MSG__DETAIL__NAV_STATUS_MSG__BUILDER_HPP_
