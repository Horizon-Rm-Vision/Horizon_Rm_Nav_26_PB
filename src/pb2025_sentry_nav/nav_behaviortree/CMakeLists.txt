cmake_minimum_required(VERSION 3.8)
project(nav_behaviortree)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)

# 定义依赖包列表
set(THIS_PACKAGE_INCLUDE_DEPENDS
    rclcpp
    std_msgs
    geometry_msgs
    behaviortree_cpp
    wp_map_tools
    rclcpp_action
    rclcpp_components
    nav2_msgs
    sp_msgs
    example_interfaces
)

# 使用标准ament_cmake方式查找依赖
foreach(PACKAGE ${THIS_PACKAGE_INCLUDE_DEPENDS})
  find_package(${PACKAGE} REQUIRED)
endforeach()

# 查找Qt5依赖
find_package(Qt5 REQUIRED COMPONENTS Widgets)

# 查找RViz相关依赖
find_package(pluginlib REQUIRED)
find_package(rviz_common REQUIRED)
find_package(rviz_default_plugins REQUIRED)
find_package(rviz_rendering REQUIRED)

# 添加可执行文件
add_executable(nav_behaviortree 
    src/behaviortree_nav.cpp
)

# 链接依赖库
ament_target_dependencies(nav_behaviortree 
  ${THIS_PACKAGE_INCLUDE_DEPENDS}
  pluginlib
  rviz_common
  rviz_default_plugins
  rviz_rendering
)

target_link_libraries(nav_behaviortree 
  Qt5::Widgets
)

include_directories(
  include
)

# 安装目标
install(TARGETS
  nav_behaviortree
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  launch
  tree
  config
  DESTINATION share/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
