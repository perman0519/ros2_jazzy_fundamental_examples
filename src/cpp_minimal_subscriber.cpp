/**
 * @file cpp_minimal_subscriber.cpp
 * @author Song Junsang (songpil10117@naver.com))
 * @brief Demonstrates subscribing to messages on a ROS 2 topic
 * @version 0.1
 * @date 2026-11-25
 * 
 * @copyright Copyright (c) 2026
 * 
*/

#include "rclcpp/rclcpp.hpp" // ROS 2 C++ Clinet Library
#include "std_msgs/msg/string.hpp" // Handling String

using std::placeholders::_1; // Placeholder for callback function

class MinimalCppSubscriber : public rclcpp::Node
{
public:
    MinimalCppSubscriber() : Node("minimal_cpp_subscriber")
    {
        subscriber_ = create_subscription<std_msgs::msg::String>(
            "/cpp_example_topic",
            10,
            std::bind(&MinimalCppSubscriber::topicCallback,
            this,
            _1
            )
        );
    }

    void topicCallback(const std_msgs::msg::String & msg) const
    {
        RCLCPP_INFO_STREAM(get_logger(), "I heard: " << msg.data.c_str());
    }

private:
    // Member varibles
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscriber_;
};

int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);

    auto minimal_cpp_subscriber_node = std::make_shared<MinimalCppSubscriber>();
    rclcpp::spin(minimal_cpp_subscriber_node);

    rclcpp::shutdown();

    return 0;

}
