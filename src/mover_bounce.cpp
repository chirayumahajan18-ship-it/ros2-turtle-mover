#include <chrono>
#include <cmath>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim_msgs/msg/pose.hpp"

using namespace std::chrono_literals;

class TurtleMover : public rclcpp::Node {
public:
  TurtleMover() : Node("turtle_mover") {
    publisher_ = create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);

    subscriber_ = create_subscription<turtlesim_msgs::msg::Pose>(
      "/turtle1/pose", 10,
      [this](const turtlesim_msgs::msg::Pose & pose) {
        x_ = pose.x;
        y_ = pose.y;
        theta_ = pose.theta;
      });

    timer_ = create_wall_timer(100ms, [this]() {
      geometry_msgs::msg::Twist msg;
      bool near_wall = (x_ > 9.5 || x_ < 1.5 || y_ > 9.5 || y_ < 1.5);

      if (near_wall) {
        double target = std::atan2(5.5 - y_, 5.5 - x_);
        double error = std::atan2(std::sin(target - theta_), std::cos(target - theta_));

        if (std::fabs(error) > 0.2) {
          msg.linear.x = 0.0;
          msg.angular.z = (error > 0) ? 2.0 : -2.0;
          RCLCPP_INFO(get_logger(), "Wall is near. Turning! x=%.2f y=%.2f", x_, y_);
        } else {
          msg.linear.x = 1.5;
        }
      } else {
        msg.linear.x = 1.5;
      }
      publisher_->publish(msg);
    });
  }

private:
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::Subscription<turtlesim_msgs::msg::Pose>::SharedPtr subscriber_;
  rclcpp::TimerBase::SharedPtr timer_;
  double x_ = 5.5;
  double y_ = 5.5;
  double theta_ = 0.0;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TurtleMover>());
  rclcpp::shutdown();
  return 0;
}
