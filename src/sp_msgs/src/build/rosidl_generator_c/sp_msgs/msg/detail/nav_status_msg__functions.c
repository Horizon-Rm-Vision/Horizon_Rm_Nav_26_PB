// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from sp_msgs:msg/NavStatusMsg.idl
// generated code does not contain a copyright notice
#include "sp_msgs/msg/detail/nav_status_msg__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
sp_msgs__msg__NavStatusMsg__init(sp_msgs__msg__NavStatusMsg * msg)
{
  if (!msg) {
    return false;
  }
  // game_progress
  // stage_remain_time
  // current_hp
  // ally_outpost_hp
  // x
  // y
  // bullets
  // angle
  // state
  // energy_state
  return true;
}

void
sp_msgs__msg__NavStatusMsg__fini(sp_msgs__msg__NavStatusMsg * msg)
{
  if (!msg) {
    return;
  }
  // game_progress
  // stage_remain_time
  // current_hp
  // ally_outpost_hp
  // x
  // y
  // bullets
  // angle
  // state
  // energy_state
}

bool
sp_msgs__msg__NavStatusMsg__are_equal(const sp_msgs__msg__NavStatusMsg * lhs, const sp_msgs__msg__NavStatusMsg * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // game_progress
  if (lhs->game_progress != rhs->game_progress) {
    return false;
  }
  // stage_remain_time
  if (lhs->stage_remain_time != rhs->stage_remain_time) {
    return false;
  }
  // current_hp
  if (lhs->current_hp != rhs->current_hp) {
    return false;
  }
  // ally_outpost_hp
  if (lhs->ally_outpost_hp != rhs->ally_outpost_hp) {
    return false;
  }
  // x
  if (lhs->x != rhs->x) {
    return false;
  }
  // y
  if (lhs->y != rhs->y) {
    return false;
  }
  // bullets
  if (lhs->bullets != rhs->bullets) {
    return false;
  }
  // angle
  if (lhs->angle != rhs->angle) {
    return false;
  }
  // state
  if (lhs->state != rhs->state) {
    return false;
  }
  // energy_state
  if (lhs->energy_state != rhs->energy_state) {
    return false;
  }
  return true;
}

bool
sp_msgs__msg__NavStatusMsg__copy(
  const sp_msgs__msg__NavStatusMsg * input,
  sp_msgs__msg__NavStatusMsg * output)
{
  if (!input || !output) {
    return false;
  }
  // game_progress
  output->game_progress = input->game_progress;
  // stage_remain_time
  output->stage_remain_time = input->stage_remain_time;
  // current_hp
  output->current_hp = input->current_hp;
  // ally_outpost_hp
  output->ally_outpost_hp = input->ally_outpost_hp;
  // x
  output->x = input->x;
  // y
  output->y = input->y;
  // bullets
  output->bullets = input->bullets;
  // angle
  output->angle = input->angle;
  // state
  output->state = input->state;
  // energy_state
  output->energy_state = input->energy_state;
  return true;
}

sp_msgs__msg__NavStatusMsg *
sp_msgs__msg__NavStatusMsg__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  sp_msgs__msg__NavStatusMsg * msg = (sp_msgs__msg__NavStatusMsg *)allocator.allocate(sizeof(sp_msgs__msg__NavStatusMsg), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(sp_msgs__msg__NavStatusMsg));
  bool success = sp_msgs__msg__NavStatusMsg__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
sp_msgs__msg__NavStatusMsg__destroy(sp_msgs__msg__NavStatusMsg * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    sp_msgs__msg__NavStatusMsg__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
sp_msgs__msg__NavStatusMsg__Sequence__init(sp_msgs__msg__NavStatusMsg__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  sp_msgs__msg__NavStatusMsg * data = NULL;

  if (size) {
    data = (sp_msgs__msg__NavStatusMsg *)allocator.zero_allocate(size, sizeof(sp_msgs__msg__NavStatusMsg), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = sp_msgs__msg__NavStatusMsg__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        sp_msgs__msg__NavStatusMsg__fini(&data[i - 1]);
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
sp_msgs__msg__NavStatusMsg__Sequence__fini(sp_msgs__msg__NavStatusMsg__Sequence * array)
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
      sp_msgs__msg__NavStatusMsg__fini(&array->data[i]);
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

sp_msgs__msg__NavStatusMsg__Sequence *
sp_msgs__msg__NavStatusMsg__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  sp_msgs__msg__NavStatusMsg__Sequence * array = (sp_msgs__msg__NavStatusMsg__Sequence *)allocator.allocate(sizeof(sp_msgs__msg__NavStatusMsg__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = sp_msgs__msg__NavStatusMsg__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
sp_msgs__msg__NavStatusMsg__Sequence__destroy(sp_msgs__msg__NavStatusMsg__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    sp_msgs__msg__NavStatusMsg__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
sp_msgs__msg__NavStatusMsg__Sequence__are_equal(const sp_msgs__msg__NavStatusMsg__Sequence * lhs, const sp_msgs__msg__NavStatusMsg__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!sp_msgs__msg__NavStatusMsg__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
sp_msgs__msg__NavStatusMsg__Sequence__copy(
  const sp_msgs__msg__NavStatusMsg__Sequence * input,
  sp_msgs__msg__NavStatusMsg__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(sp_msgs__msg__NavStatusMsg);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    sp_msgs__msg__NavStatusMsg * data =
      (sp_msgs__msg__NavStatusMsg *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!sp_msgs__msg__NavStatusMsg__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          sp_msgs__msg__NavStatusMsg__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!sp_msgs__msg__NavStatusMsg__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
