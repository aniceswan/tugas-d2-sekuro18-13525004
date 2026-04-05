#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <std_msgs/msg/string.hpp>
#include <string>

class DestroyerMove : public rclcpp::Node
{
public:
  DestroyerMove() : Node("move_destroyer"),
    current_type_("Unknown")
  {
    sub_power_ = this->create_subscription<geometry_msgs::msg::Twist>(
      "power_destroyer", 10,
      std::bind(&DestroyerMove::power_callback, this, std::placeholders::_1));

    sub_move_type_ = this->create_subscription<std_msgs::msg::String>(
      "move_type", 10,
      std::bind(&DestroyerMove::type_callback, this, std::placeholders::_1));

    RCLCPP_INFO(this->get_logger(), "Move destroyer started");
  }

private:
  void type_callback(const std_msgs::msg::String::SharedPtr msg)
  {
    current_type_ = msg->data;
  }

  void power_callback(const geometry_msgs::msg::Twist::SharedPtr msg)
  {
    std::string orientation = determine_orientation(msg);
    std::string omni = determine_omni(msg);

    RCLCPP_INFO(this->get_logger(), "Tipe KendaliAktif: %s", current_type_.c_str());
    RCLCPP_INFO(this->get_logger(), "Orientasi Gerak : %s", orientation.c_str());
    RCLCPP_INFO(this->get_logger(), "FL : %s", omni_fl(msg).c_str());
    RCLCPP_INFO(this->get_logger(), "FR : %s", omni_fr(msg).c_str());
    RCLCPP_INFO(this->get_logger(), "BL : %s", omni_bl(msg).c_str());
    RCLCPP_INFO(this->get_logger(), "BR : %s", omni_br(msg).c_str());
  }

  std::string determine_orientation(const geometry_msgs::msg::Twist::SharedPtr & msg)
  {
    std::string result;

    if (msg->linear.x > 0) {
      result += "Maju";
    } else if (msg->linear.x < 0) {
      result += "Mundur";
    }

    if (msg->linear.y > 0) {
      if (!result.empty()) result += " ";
      result += "Geser Kiri";
    } else if (msg->linear.y < 0) {
      if (!result.empty()) result += " ";
      result += "Geser Kanan";
    }

    if (msg->angular.z > 0) {
      if (!result.empty()) result += " ";
      result += "Berputar Kiri";
    } else if (msg->angular.z < 0) {
      if (!result.empty()) result += " ";
      result += "Berputar Kanan";
    }

    if (result.empty()) {
      result = "Berhenti";
    }

    return result;
  }

  std::string wheel_direction(double speed)
  {
    if (speed > 0) return "maju";
    if (speed < 0) return "mundur";
    return "berhenti";
  }

  // rumus inverse kinematics omni wheel 45 derajat
  std::string omni_fl(const geometry_msgs::msg::Twist::SharedPtr & msg) {
    double speed = msg->linear.x - msg->linear.y - msg->angular.z;
    return wheel_direction(speed);
  }
  std::string omni_fr(const geometry_msgs::msg::Twist::SharedPtr & msg) {
    double speed = msg->linear.x + msg->linear.y + msg->angular.z;
    return wheel_direction(speed);
  }
  std::string omni_bl(const geometry_msgs::msg::Twist::SharedPtr & msg) {
    double speed = msg->linear.x + msg->linear.y - msg->angular.z;
    return wheel_direction(speed);
  }
  std::string omni_br(const geometry_msgs::msg::Twist::SharedPtr & msg) {
    double speed = msg->linear.x - msg->linear.y + msg->angular.z;
    return wheel_direction(speed);
  }

  std::string determine_omni(const geometry_msgs::msg::Twist::SharedPtr & msg)
  {
    return "FL:" + omni_fl(msg) + " FR:" + omni_fr(msg) +
           " BL:" + omni_bl(msg) + " BR:" + omni_br(msg);
  }

  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr sub_power_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr sub_move_type_;
  std::string current_type_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DestroyerMove>());
  rclcpp::shutdown();
  return 0;
}
