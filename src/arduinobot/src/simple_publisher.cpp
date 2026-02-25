#include <memory>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp/timer.hpp>
#include <std_msgs/msg/string.hpp>

#include <chrono>

using namespace std::chrono_literals;

class SimplePublisher : public rclcpp::Node {
  public:
    SimplePublisher() : Node("simple_publisher"), m_Counter(0)
    {
      m_Pub = create_publisher<std_msgs::msg::String>("chatter", 10);
      m_Timer = create_wall_timer(1s, std::bind(&SimplePublisher::timerCallBack, this));

      RCLCPP_INFO(get_logger(), "Publishing at 1 Hz");
    }
    void timerCallBack()
    {
      auto message = std_msgs::msg::String();
      message.data = "Hello ROS 2 - counter: " + std::to_string(m_Counter++);
      m_Pub->publish(message);
    }
  private:
    unsigned int m_Counter;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr m_Pub;
    rclcpp::TimerBase::SharedPtr m_Timer;
};


int main(int argc, char* argv[]) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<SimplePublisher>();
  rclcpp::spin(node);
  rclcpp::shutdown();

  return 0;
}
