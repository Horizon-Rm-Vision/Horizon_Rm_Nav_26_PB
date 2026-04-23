// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from sp_msgs:msg/NavVelocityMsg.idl
// generated code does not contain a copyright notice

#ifndef SP_MSGS__MSG__DETAIL__NAV_VELOCITY_MSG__STRUCT_H_
#define SP_MSGS__MSG__DETAIL__NAV_VELOCITY_MSG__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/NavVelocityMsg in the package sp_msgs.
typedef struct sp_msgs__msg__NavVelocityMsg
{
  float vx;
  float vy;
  float wz;
} sp_msgs__msg__NavVelocityMsg;

// Struct for a sequence of sp_msgs__msg__NavVelocityMsg.
typedef struct sp_msgs__msg__NavVelocityMsg__Sequence
{
  sp_msgs__msg__NavVelocityMsg * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} sp_msgs__msg__NavVelocityMsg__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // SP_MSGS__MSG__DETAIL__NAV_VELOCITY_MSG__STRUCT_H_
