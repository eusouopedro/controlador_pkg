cmake_minimum_required(VERSION 3.8)
project(controlador)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

include_directories(
  include
)

add_executable(motor_node src/motor.cpp src/motor_node.cpp)
ament_target_dependencies(motor_node rclcpp std_msgs)

add_executable(controller_node src/controller_node.cpp src/PID.cpp)
ament_target_dependencies(controller_node rclcpp std_msgs)

install(TARGETS
  motor_node
  controller_node
  DESTINATION lib/${PROJECT_NAME})


ament_package()