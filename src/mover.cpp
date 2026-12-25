#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals;

class TurtleSquare : public rclcpp::Node {
public:
  TurtleSquare() : Node("turtle_square") {
    publisher_ = create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);

    timer_ = create_wall_timer(100ms, [this]() {
      geometry_msgs::msg::Twist msg;

      if (moving_forward_) {
        msg.linear.x = 1.0;              // go forward
        ticks_++;
        if (ticks_ >= 20) {              // 2 seconds
          moving_forward_ = false;
          ticks_ = 0;
        }
      } else {
        msg.angular.z = 1.5708;          // turn 90 degrees in 1 second
        ticks_++;
        if (ticks_ >= 10) {              // 1 second
          moving_forward_ = true;
          ticks_ = 0;
          sides_++;
          RCLCPP_INFO(get_logger(), "Side %d done", sides_);
        }
      }
      publisher_->publish(msg);
    });
  }

private:
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  bool moving_forward_ = true;
  int ticks_ = 0;
  int sides_ = 0;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TurtleSquare>());
  rclcpp::shutdown();
  return 0;
}
