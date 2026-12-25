cmake_minimum_required(VERSION 3.10)
project(turtle_mover)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_srvs REQUIRED)

add_executable(mover src/mover.cpp)
target_link_libraries(mover PRIVATE rclcpp::rclcpp ${geometry_msgs_TARGETS})

add_executable(clear_client src/clear_client.cpp)
target_link_libraries(clear_client PRIVATE rclcpp::rclcpp ${std_srvs_TARGETS})
add_executable(reset_client src/reset_client.cpp)
target_link_libraries(reset_client PRIVATE rclcpp::rclcpp ${std_srvs_TARGETS})
install(TARGETS mover clear_client reset_client DESTINATION lib/${PROJECT_NAME})

ament_package()
