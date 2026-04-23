// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from sp_msgs:msg/NavVelocityMsg.idl
// generated code does not contain a copyright notice
#include "sp_msgs/msg/detail/nav_velocity_msg__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
sp_msgs__msg__NavVelocityMsg__init(sp_msgs__msg__NavVelocityMsg * msg)
{
  if (!msg) {
    return false;
  }
  // vx
  // vy
  // wz
  return true;
}

void
sp_msgs__msg__NavVelocityMsg__fini(sp_msgs__msg__NavVelocityMsg * msg)
{
  if (!msg) {
    return;
  }
  // vx
  // vy
  // wz
}

bool
sp_msgs__msg__NavVelocityMsg__are_equal(const sp_msgs__msg__NavVelocityMsg * lhs, const sp_msgs__msg__NavVelocityMsg * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // vx
  if (lhs->vx != rhs->vx) {
    return false;
  }
  // vy
  if (lhs->vy != rhs->vy) {
    return false;
  }
  // wz
  if (lhs->wz != rhs->wz) {
    return false;
  }
  return true;
}

bool
sp_msgs__msg__NavVelocityMsg__copy(
  const sp_msgs__msg__NavVelocityMsg * input,
  sp_msgs__msg__NavVelocityMsg * output)
{
  if (!input || !output) {
    return false;
  }
  // vx
  output->vx = input->vx;
  // vy
  output->vy = input->vy;
  // wz
  output->wz = input->wz;
  return true;
}

sp_msgs__msg__NavVelocityMsg *
sp_msgs__msg__NavVelocityMsg__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  sp_msgs__msg__NavVelocityMsg * msg = (sp_msgs__msg__NavVelocityMsg *)allocator.allocate(sizeof(sp_msgs__msg__NavVelocityMsg), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(sp_msgs__msg__NavVelocityMsg));
  bool success = sp_msgs__msg__NavVelocityMsg__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
sp_msgs__msg__NavVelocityMsg__destroy(sp_msgs__msg__NavVelocityMsg * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    sp_msgs__msg__NavVelocityMsg__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
sp_msgs__msg__NavVelocityMsg__Sequence__init(sp_msgs__msg__NavVelocityMsg__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  sp_msgs__msg__NavVelocityMsg * data = NULL;

  if (size) {
    data = (sp_msgs__msg__NavVelocityMsg *)allocator.zero_allocate(size, sizeof(sp_msgs__msg__NavVelocityMsg), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = sp_msgs__msg__NavVelocityMsg__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        sp_msgs__msg__NavVelocityMsg__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
sp_msgs__msg__NavVelocityMsg__Sequence__fini(sp_msgs__msg__NavVelocityMsg__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      sp_msgs__msg__NavVelocityMsg__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

sp_msgs__msg__NavVelocityMsg__Sequence *
sp_msgs__msg__NavVelocityMsg__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  sp_msgs__msg__NavVelocityMsg__Sequence * array = (sp_msgs__msg__NavVelocityMsg__Sequence *)allocator.allocate(sizeof(sp_msgs__msg__NavVelocityMsg__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = sp_msgs__msg__NavVelocityMsg__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
sp_msgs__msg__NavVelocityMsg__Sequence__destroy(sp_msgs__msg__NavVelocityMsg__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    sp_msgs__msg__NavVelocityMsg__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
sp_msgs__msg__NavVelocityMsg__Sequence__are_equal(const sp_msgs__msg__NavVelocityMsg__Sequence * lhs, const sp_msgs__msg__NavVelocityMsg__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!sp_msgs__msg__NavVelocityMsg__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
sp_msgs__msg__NavVelocityMsg__Sequence__copy(
  const sp_msgs__msg__NavVelocityMsg__Sequence * input,
  sp_msgs__msg__NavVelocityMsg__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(sp_msgs__msg__NavVelocityMsg);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    sp_msgs__msg__NavVelocityMsg * data =
      (sp_msgs__msg__NavVelocityMsg *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!sp_msgs__msg__NavVelocityMsg__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          sp_msgs__msg__NavVelocityMsg__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!sp_msgs__msg__NavVelocityMsg__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
