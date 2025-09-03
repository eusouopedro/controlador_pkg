#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"

using namespace std::chrono_literals;

class ErrorPublisher : public rclcpp::Node
{
public:
  ErrorPublisher()
  : Node("error_publisher"), count_(0)
  {
    publisher_ = this->create_publisher<std_msgs::msg::Float32>("topic", 10);
    auto timer_callback =
      [this]() -> void {
        auto message = std_msgs::msg::Float32();
        message.data = 5;
        RCLCPP_INFO(this->get_logger(), "Erro: '%f'", message.data);
        this->publisher_->publish(message);
      };
    timer_ = this->create_wall_timer(500ms, timer_callback);
  }

private:
  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr publisher_;
  size_t count_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ErrorPublisher>());
  rclcpp::shutdown();
  return 0;
}