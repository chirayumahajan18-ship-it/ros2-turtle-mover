#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "std_srvs/srv/empty.hpp"

using namespace std::chrono_literals;

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("reset_client");
  auto client = node->create_client<std_srvs::srv::Empty>("/reset");

  while (!client->wait_for_service(1s)) {
    if (!rclcpp::ok()) {
      return 1;
    }
    RCLCPP_INFO(node->get_logger(), "Waiting for /reset service...");
  }

  auto request = std::make_shared<std_srvs::srv::Empty::Request>();
  client->async_send_request(
    request,
    [node](rclcpp::Client<std_srvs::srv::Empty>::SharedFuture) {
      RCLCPP_INFO(node->get_logger(), "Screen reseted!");
      rclcpp::shutdown();
    });

  rclcpp::spin(node);
  return 0;
}
