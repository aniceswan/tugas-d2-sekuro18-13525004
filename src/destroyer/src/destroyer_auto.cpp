#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <random>

class DestroyerAuto : public rclcpp::Node
{
public:
  DestroyerAuto() : Node("auto_mode_destroyer"),
    gen_(rd_()), dist_(0, 6)
  {
    publisher_auto_ = this->create_publisher<geometry_msgs::msg::Twist>("autonomous_destroyer", 10);
    timer_ = this->create_wall_timer(
      std::chrono::milliseconds(500), // 2Hz
      std::bind(&DestroyerAuto::timer_callback, this));
    RCLCPP_INFO(this->get_logger(), "Auto mode destroyer started (2Hz)");
  }

private:
  void timer_callback()
  {
    auto msg = geometry_msgs::msg::Twist();
    int direction = dist_(gen_);

    switch (direction) {
      case 0: // Maju
        msg.linear.x = 5.0;
        break;
      case 1: // Mundur
        msg.linear.x = -5.0;
        break;
      case 2: // Geser Kiri
        msg.linear.y = 5.0;
        break;
      case 3: // Geser Kanan
        msg.linear.y = -5.0;
        break;
      case 4: // Berputar Kiri
        msg.angular.z = 1.0;
        break;
      case 5: // Berputar Kanan
        msg.angular.z = -1.0;
        break;
      case 6: // Berhenti
        break;
    }

    publisher_auto_->publish(msg);
    RCLCPP_INFO(this->get_logger(), "Autonomous: linear.x=%.2f, linear.y=%.2f, yaw=%.2f",
      msg.linear.x, msg.linear.y, msg.angular.z);
  }

  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_auto_;
  rclcpp::TimerBase::SharedPtr timer_;
  std::random_device rd_;
  std::mt19937 gen_;
  std::uniform_int_distribution<> dist_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DestroyerAuto>());
  rclcpp::shutdown();
  return 0;
}
