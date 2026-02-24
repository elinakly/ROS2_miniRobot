#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include <random>

using namespace std::chrono_literals;

class FakeSensor : public rclcpp::Node
{
public:
    FakeSensor() : Node("fake_sensor")
    {
        publisher_ = this->create_publisher<sensor_msgs::msg::LaserScan>("/scan", 10);
        timer_ = this->create_wall_timer(
            500ms,
            std::bind(&FakeSensor::publish_scan, this));
    }

private:
    void publish_scan()
    {
        auto msg = sensor_msgs::msg::LaserScan();
        msg.header.stamp = this->get_clock()->now();
        msg.header.frame_id = "base_link";

        msg.angle_min = -1.57;
        msg.angle_max = 1.57;
        msg.angle_increment = 0.1;

        msg.range_min = 0.0;
        msg.range_max = 10.0;

        int size = (msg.angle_max - msg.angle_min) / msg.angle_increment;
        msg.ranges.resize(size);

        static std::default_random_engine gen;
        static std::uniform_real_distribution<float> dist(0.2, 2.0);

        for (int i = 0; i < size; ++i)
            msg.ranges[i] = dist(gen);

        publisher_->publish(msg);
        RCLCPP_INFO(this->get_logger(), "Fake scan published");
    }

    rclcpp::Publisher<sensor_msgs::msg::LaserScan>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<FakeSensor>());
    rclcpp::shutdown();
    return 0;
}