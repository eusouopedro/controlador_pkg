#include <memory>
#include <chrono>
#include "motor.h"

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"

using namespace std::chrono_literals;

class MotorNode : public rclcpp::Node
{
public:
  MotorNode()
  : Node("MotorNode"),
  motor_(2.0, 0.5, 0.05)
  {

    saida = 0.0;

    publisher_ = this->create_publisher<std_msgs::msg::Float32>("velocidade", 10);
    auto topic_callback =
      [this](std_msgs::msg::Float32::UniquePtr msg) -> void {
        RCLCPP_INFO(this->get_logger(), "Valor de controle recebido: '%f'", msg->data);
        saida = simulaMotor(msg->data);
      };

    auto timer_callback =
      [this]() -> void {
        auto saidaVelocidade = std_msgs::msg::Float32();
        saidaVelocidade.data = saida;
        this->publisher_->publish(saidaVelocidade);
        RCLCPP_INFO(this->get_logger(), "Velocidade do Motor: '%f'", saidaVelocidade.data);
      };

      timer_ = this->create_wall_timer(50ms, timer_callback);
    subscription_ =
      this->create_subscription<std_msgs::msg::Float32>("controle", 10, topic_callback);
  }

private:
  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr subscription_;
  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr publisher_;
  Motor motor_;
  double saida;

  double simulaMotor(double controle){
    double velocidade = motor_.simula(controle);
    return velocidade;
  }
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MotorNode>());
  rclcpp::shutdown();
  return 0;
}