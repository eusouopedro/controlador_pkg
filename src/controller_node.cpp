#include <memory>
#include "PID.h"

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"

class ControllerNode : public rclcpp::Node
{
public:
  ControllerNode()
  : Node("ControllerNode"),setpoint(10.0),
  pid(1, 1.0, 0.1, 0.05)
  {

    publisher_ = this->create_publisher<std_msgs::msg::Float32>("controle", 10);
    auto topic_callback =
      [this](std_msgs::msg::Float32::UniquePtr msg) -> void {
        RCLCPP_INFO(this->get_logger(), "Velocidade recebida: '%f'", msg->data);
        auto saidaControle = std_msgs::msg::Float32();
        saidaControle.data = pid.calcula(setpoint, msg->data);
        this->publisher_->publish(saidaControle);
        RCLCPP_INFO(this->get_logger(), "Saída de Controle: '%f'", saidaControle.data);
      };
    subscription_ =
      this->create_subscription<std_msgs::msg::Float32>("velocidade", 10, topic_callback);
  }

private:
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr subscription_;
  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr publisher_;
  double setpoint;
  PID pid;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ControllerNode>());
  rclcpp::shutdown();
  return 0;
}