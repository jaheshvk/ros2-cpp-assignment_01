#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "entri_ros2_pubsub_cpp/msg/robot_status.hpp"

class RobotStatusSubscriber : public rclcpp::Node
{
public:
  RobotStatusSubscriber()
  : Node("minimal_subscriber")
  {
    subscription_ = this->create_subscription<entri_ros2_pubsub_cpp::msg::RobotStatus>(
      "robot_status", 10,
      std::bind(&RobotStatusSubscriber::topic_callback, this, std::placeholders::_1));
  }

private:
  void topic_callback(const entri_ros2_pubsub_cpp::msg::RobotStatus::SharedPtr msg) const
  {
    RCLCPP_INFO(
      this->get_logger(),
      "Robot %d is at %.1f%% battery. Status: %s",
      msg->robot_id,
      msg->battery_level,
      msg->status_message.c_str());
  }

  rclcpp::Subscription<entri_ros2_pubsub_cpp::msg::RobotStatus>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<RobotStatusSubscriber>());
  rclcpp::shutdown();
  return 0;
}