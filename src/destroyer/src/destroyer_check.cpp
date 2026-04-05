#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <std_msgs/msg/string.hpp>

class DestroyerCheck : public rclcpp::Node
{
public:
  DestroyerCheck() : Node("check_move_destroyer")
  {
    sub_drive_ = this->create_subscription<geometry_msgs::msg::Twist>(
      "drive_destroyer", 10,
      std::bind(&DestroyerCheck::drive_callback, this, std::placeholders::_1));

    sub_auto_ = this->create_subscription<geometry_msgs::msg::Twist>(
      "autonomous_destroyer", 10,
      std::bind(&DestroyerCheck::auto_callback, this, std::placeholders::_1));

    pub_power_ = this->create_publisher<geometry_msgs::msg::Twist>("power_destroyer", 10);
    pub_move_type_ = this->create_publisher<std_msgs::msg::String>("move_type", 10);

    RCLCPP_INFO(this->get_logger(), "Check move destroyer started");
  }

private:
  void drive_callback(const geometry_msgs::msg::Twist::SharedPtr msg)
  {
    RCLCPP_INFO(this->get_logger(),
      "Received from Driver: linear.x=%.2f, linear.y=%.2f, yaw=%.2f",
      msg->linear.x, msg->linear.y, msg->angular.z);

    pub_power_->publish(*msg);

    auto type_msg = std_msgs::msg::String();
    type_msg.data = "Driver";
    pub_move_type_->publish(type_msg);
  }

  void auto_callback(const geometry_msgs::msg::Twist::SharedPtr msg)
  {
    RCLCPP_INFO(this->get_logger(),
      "Received from Autonomous: linear.x=%.2f, linear.y=%.2f, yaw=%.2f",
      msg->linear.x, msg->linear.y, msg->angular.z);

    pub_power_->publish(*msg);

    auto type_msg = std_msgs::msg::String();
    type_msg.data = "Autonomous";
    pub_move_type_->publish(type_msg);
  }

  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr sub_drive_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr sub_auto_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_power_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_move_type_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DestroyerCheck>());
  rclcpp::shutdown();
  return 0;
}
