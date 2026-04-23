// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from sp_msgs:msg/NavStatusMsg.idl
// generated code does not contain a copyright notice

#ifndef SP_MSGS__MSG__DETAIL__NAV_STATUS_MSG__STRUCT_HPP_
#define SP_MSGS__MSG__DETAIL__NAV_STATUS_MSG__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__sp_msgs__msg__NavStatusMsg __attribute__((deprecated))
#else
# define DEPRECATED__sp_msgs__msg__NavStatusMsg __declspec(deprecated)
#endif

namespace sp_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct NavStatusMsg_
{
  using Type = NavStatusMsg_<ContainerAllocator>;

  explicit NavStatusMsg_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->game_progress = 0;
      this->stage_remain_time = 0;
      this->current_hp = 0;
      this->ally_outpost_hp = 0;
      this->x = 0.0f;
      this->y = 0.0f;
      this->bullets = 0;
      this->angle = 0.0f;
      this->state = 0;
      this->energy_state = 0;
    }
  }

  explicit NavStatusMsg_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->game_progress = 0;
      this->stage_remain_time = 0;
      this->current_hp = 0;
      this->ally_outpost_hp = 0;
      this->x = 0.0f;
      this->y = 0.0f;
      this->bullets = 0;
      this->angle = 0.0f;
      this->state = 0;
      this->energy_state = 0;
    }
  }

  // field types and members
  using _game_progress_type =
    uint8_t;
  _game_progress_type game_progress;
  using _stage_remain_time_type =
    uint16_t;
  _stage_remain_time_type stage_remain_time;
  using _current_hp_type =
    uint16_t;
  _current_hp_type current_hp;
  using _ally_outpost_hp_type =
    uint16_t;
  _ally_outpost_hp_type ally_outpost_hp;
  using _x_type =
    float;
  _x_type x;
  using _y_type =
    float;
  _y_type y;
  using _bullets_type =
    uint8_t;
  _bullets_type bullets;
  using _angle_type =
    float;
  _angle_type angle;
  using _state_type =
    uint8_t;
  _state_type state;
  using _energy_state_type =
    uint8_t;
  _energy_state_type energy_state;

  // setters for named parameter idiom
  Type & set__game_progress(
    const uint8_t & _arg)
  {
    this->game_progress = _arg;
    return *this;
  }
  Type & set__stage_remain_time(
    const uint16_t & _arg)
  {
    this->stage_remain_time = _arg;
    return *this;
  }
  Type & set__current_hp(
    const uint16_t & _arg)
  {
    this->current_hp = _arg;
    return *this;
  }
  Type & set__ally_outpost_hp(
    const uint16_t & _arg)
  {
    this->ally_outpost_hp = _arg;
    return *this;
  }
  Type & set__x(
    const float & _arg)
  {
    this->x = _arg;
    return *this;
  }
  Type & set__y(
    const float & _arg)
  {
    this->y = _arg;
    return *this;
  }
  Type & set__bullets(
    const uint8_t & _arg)
  {
    this->bullets = _arg;
    return *this;
  }
  Type & set__angle(
    const float & _arg)
  {
    this->angle = _arg;
    return *this;
  }
  Type & set__state(
    const uint8_t & _arg)
  {
    this->state = _arg;
    return *this;
  }
  Type & set__energy_state(
    const uint8_t & _arg)
  {
    this->energy_state = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    sp_msgs::msg::NavStatusMsg_<ContainerAllocator> *;
  using ConstRawPtr =
    const sp_msgs::msg::NavStatusMsg_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<sp_msgs::msg::NavStatusMsg_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<sp_msgs::msg::NavStatusMsg_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      sp_msgs::msg::NavStatusMsg_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<sp_msgs::msg::NavStatusMsg_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      sp_msgs::msg::NavStatusMsg_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<sp_msgs::msg::NavStatusMsg_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<sp_msgs::msg::NavStatusMsg_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<sp_msgs::msg::NavStatusMsg_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__sp_msgs__msg__NavStatusMsg
    std::shared_ptr<sp_msgs::msg::NavStatusMsg_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__sp_msgs__msg__NavStatusMsg
    std::shared_ptr<sp_msgs::msg::NavStatusMsg_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const NavStatusMsg_ & other) const
  {
    if (this->game_progress != other.game_progress) {
      return false;
    }
    if (this->stage_remain_time != other.stage_remain_time) {
      return false;
    }
    if (this->current_hp != other.current_hp) {
      return false;
    }
    if (this->ally_outpost_hp != other.ally_outpost_hp) {
      return false;
    }
    if (this->x != other.x) {
      return false;
    }
    if (this->y != other.y) {
      return false;
    }
    if (this->bullets != other.bullets) {
      return false;
    }
    if (this->angle != other.angle) {
      return false;
    }
    if (this->state != other.state) {
      return false;
    }
    if (this->energy_state != other.energy_state) {
      return false;
    }
    return true;
  }
  bool operator!=(const NavStatusMsg_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct NavStatusMsg_

// alias to use template instance with default allocator
using NavStatusMsg =
  sp_msgs::msg::NavStatusMsg_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace sp_msgs

#endif  // SP_MSGS__MSG__DETAIL__NAV_STATUS_MSG__STRUCT_HPP_
