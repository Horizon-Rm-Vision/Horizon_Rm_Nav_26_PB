// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from sp_msgs:msg/NavStatusMsg.idl
// generated code does not contain a copyright notice

#ifndef SP_MSGS__MSG__DETAIL__NAV_STATUS_MSG__STRUCT_H_
#define SP_MSGS__MSG__DETAIL__NAV_STATUS_MSG__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/NavStatusMsg in the package sp_msgs.
typedef struct sp_msgs__msg__NavStatusMsg
{
  uint8_t game_progress;
  uint16_t stage_remain_time;
  uint16_t current_hp;
  uint16_t ally_outpost_hp;
  float x;
  float y;
  uint8_t bullets;
  float angle;
  uint8_t state;
  uint8_t energy_state;
} sp_msgs__msg__NavStatusMsg;

// Struct for a sequence of sp_msgs__msg__NavStatusMsg.
typedef struct sp_msgs__msg__NavStatusMsg__Sequence
{
  sp_msgs__msg__NavStatusMsg * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} sp_msgs__msg__NavStatusMsg__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // SP_MSGS__MSG__DETAIL__NAV_STATUS_MSG__STRUCT_H_
