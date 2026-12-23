cmake_minimum_required(VERSION 3.10)
project(turtle_mover)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(turtlesim_msgs REQUIRED)

add_executable(mover src/mover.cpp)
target_link_libraries(mover PRIVATE
  rclcpp::rclcpp
  ${geometry_msgs_TARGETS}
  ${turtlesim_msgs_TARGETS})

install(TARGETS mover DESTINATION lib/${PROJECT_NAME})

ament_package()
