# generated from rosidl_generator_py/resource/_idl.py.em
# with input from sp_msgs:msg/NavStatusMsg.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_NavStatusMsg(type):
    """Metaclass of message 'NavStatusMsg'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('sp_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'sp_msgs.msg.NavStatusMsg')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__nav_status_msg
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__nav_status_msg
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__nav_status_msg
            cls._TYPE_SUPPORT = module.type_support_msg__msg__nav_status_msg
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__nav_status_msg

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class NavStatusMsg(metaclass=Metaclass_NavStatusMsg):
    """Message class 'NavStatusMsg'."""

    __slots__ = [
        '_game_progress',
        '_stage_remain_time',
        '_current_hp',
        '_ally_outpost_hp',
        '_x',
        '_y',
        '_bullets',
        '_angle',
        '_state',
        '_energy_state',
    ]

    _fields_and_field_types = {
        'game_progress': 'uint8',
        'stage_remain_time': 'uint16',
        'current_hp': 'uint16',
        'ally_outpost_hp': 'uint16',
        'x': 'float',
        'y': 'float',
        'bullets': 'uint8',
        'angle': 'float',
        'state': 'uint8',
        'energy_state': 'uint8',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.game_progress = kwargs.get('game_progress', int())
        self.stage_remain_time = kwargs.get('stage_remain_time', int())
        self.current_hp = kwargs.get('current_hp', int())
        self.ally_outpost_hp = kwargs.get('ally_outpost_hp', int())
        self.x = kwargs.get('x', float())
        self.y = kwargs.get('y', float())
        self.bullets = kwargs.get('bullets', int())
        self.angle = kwargs.get('angle', float())
        self.state = kwargs.get('state', int())
        self.energy_state = kwargs.get('energy_state', int())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.game_progress != other.game_progress:
            return False
        if self.stage_remain_time != other.stage_remain_time:
            return False
        if self.current_hp != other.current_hp:
            return False
        if self.ally_outpost_hp != other.ally_outpost_hp:
            return False
        if self.x != other.x:
            return False
        if self.y != other.y:
            return False
        if self.bullets != other.bullets:
            return False
        if self.angle != other.angle:
            return False
        if self.state != other.state:
            return False
        if self.energy_state != other.energy_state:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def game_progress(self):
        """Message field 'game_progress'."""
        return self._game_progress

    @game_progress.setter
    def game_progress(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'game_progress' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'game_progress' field must be an unsigned integer in [0, 255]"
        self._game_progress = value

    @builtins.property
    def stage_remain_time(self):
        """Message field 'stage_remain_time'."""
        return self._stage_remain_time

    @stage_remain_time.setter
    def stage_remain_time(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'stage_remain_time' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'stage_remain_time' field must be an unsigned integer in [0, 65535]"
        self._stage_remain_time = value

    @builtins.property
    def current_hp(self):
        """Message field 'current_hp'."""
        return self._current_hp

    @current_hp.setter
    def current_hp(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'current_hp' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'current_hp' field must be an unsigned integer in [0, 65535]"
        self._current_hp = value

    @builtins.property
    def ally_outpost_hp(self):
        """Message field 'ally_outpost_hp'."""
        return self._ally_outpost_hp

    @ally_outpost_hp.setter
    def ally_outpost_hp(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'ally_outpost_hp' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'ally_outpost_hp' field must be an unsigned integer in [0, 65535]"
        self._ally_outpost_hp = value

    @builtins.property
    def x(self):
        """Message field 'x'."""
        return self._x

    @x.setter
    def x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._x = value

    @builtins.property
    def y(self):
        """Message field 'y'."""
        return self._y

    @y.setter
    def y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._y = value

    @builtins.property
    def bullets(self):
        """Message field 'bullets'."""
        return self._bullets

    @bullets.setter
    def bullets(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'bullets' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'bullets' field must be an unsigned integer in [0, 255]"
        self._bullets = value

    @builtins.property
    def angle(self):
        """Message field 'angle'."""
        return self._angle

    @angle.setter
    def angle(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'angle' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'angle' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._angle = value

    @builtins.property
    def state(self):
        """Message field 'state'."""
        return self._state

    @state.setter
    def state(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'state' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'state' field must be an unsigned integer in [0, 255]"
        self._state = value

    @builtins.property
    def energy_state(self):
        """Message field 'energy_state'."""
        return self._energy_state

    @energy_state.setter
    def energy_state(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'energy_state' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'energy_state' field must be an unsigned integer in [0, 255]"
        self._energy_state = value
