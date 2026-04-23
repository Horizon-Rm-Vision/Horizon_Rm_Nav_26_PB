// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from sp_msgs:msg/NavStatusMsg.idl
// generated code does not contain a copyright notice

#ifndef SP_MSGS__MSG__DETAIL__NAV_STATUS_MSG__FUNCTIONS_H_
#define SP_MSGS__MSG__DETAIL__NAV_STATUS_MSG__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "sp_msgs/msg/rosidl_generator_c__visibility_control.h"

#include "sp_msgs/msg/detail/nav_status_msg__struct.h"

/// Initialize msg/NavStatusMsg message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * sp_msgs__msg__NavStatusMsg
 * )) before or use
 * sp_msgs__msg__NavStatusMsg__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_sp_msgs
bool
sp_msgs__msg__NavStatusMsg__init(sp_msgs__msg__NavStatusMsg * msg);

/// Finalize msg/NavStatusMsg message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_sp_msgs
void
sp_msgs__msg__NavStatusMsg__fini(sp_msgs__msg__NavStatusMsg * msg);

/// Create msg/NavStatusMsg message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * sp_msgs__msg__NavStatusMsg__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_sp_msgs
sp_msgs__msg__NavStatusMsg *
sp_msgs__msg__NavStatusMsg__create();

/// Destroy msg/NavStatusMsg message.
/**
 * It calls
 * sp_msgs__msg__NavStatusMsg__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_sp_msgs
void
sp_msgs__msg__NavStatusMsg__destroy(sp_msgs__msg__NavStatusMsg * msg);

/// Check for msg/NavStatusMsg message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_sp_msgs
bool
sp_msgs__msg__NavStatusMsg__are_equal(const sp_msgs__msg__NavStatusMsg * lhs, const sp_msgs__msg__NavStatusMsg * rhs);

/// Copy a msg/NavStatusMsg message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_sp_msgs
bool
sp_msgs__msg__NavStatusMsg__copy(
  const sp_msgs__msg__NavStatusMsg * input,
  sp_msgs__msg__NavStatusMsg * output);

/// Initialize array of msg/NavStatusMsg messages.
/**
 * It allocates the memory for the number of elements and calls
 * sp_msgs__msg__NavStatusMsg__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_sp_msgs
bool
sp_msgs__msg__NavStatusMsg__Sequence__init(sp_msgs__msg__NavStatusMsg__Sequence * array, size_t size);

/// Finalize array of msg/NavStatusMsg messages.
/**
 * It calls
 * sp_msgs__msg__NavStatusMsg__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_sp_msgs
void
sp_msgs__msg__NavStatusMsg__Sequence__fini(sp_msgs__msg__NavStatusMsg__Sequence * array);

/// Create array of msg/NavStatusMsg messages.
/**
 * It allocates the memory for the array and calls
 * sp_msgs__msg__NavStatusMsg__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_sp_msgs
sp_msgs__msg__NavStatusMsg__Sequence *
sp_msgs__msg__NavStatusMsg__Sequence__create(size_t size);

/// Destroy array of msg/NavStatusMsg messages.
/**
 * It calls
 * sp_msgs__msg__NavStatusMsg__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_sp_msgs
void
sp_msgs__msg__NavStatusMsg__Sequence__destroy(sp_msgs__msg__NavStatusMsg__Sequence * array);

/// Check for msg/NavStatusMsg message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_sp_msgs
bool
sp_msgs__msg__NavStatusMsg__Sequence__are_equal(const sp_msgs__msg__NavStatusMsg__Sequence * lhs, const sp_msgs__msg__NavStatusMsg__Sequence * rhs);

/// Copy an array of msg/NavStatusMsg messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_sp_msgs
bool
sp_msgs__msg__NavStatusMsg__Sequence__copy(
  const sp_msgs__msg__NavStatusMsg__Sequence * input,
  sp_msgs__msg__NavStatusMsg__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // SP_MSGS__MSG__DETAIL__NAV_STATUS_MSG__FUNCTIONS_H_
