#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "geometry_msgs/msg/twist.hpp"

class Controller : public rclcpp::Node
{
public:
    Controller() : Node("controller")
    {
        this->declare_parameter("min_distance", 0.5);
        this->declare_parameter("linear_speed", 0.2);
        this->declare_parameter("angular_speed", 0.5);

        subscription_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
            "/scan",
            10,
            std::bind(&Controller::scan_callback, this, std::placeholders::_1));

        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);
    }

private:
    void scan_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg)
    {
        auto twist = geometry_msgs::msg::Twist();

        double min_distance = this->get_parameter("min_distance").as_double();
        double linear_speed = this->get_parameter("linear_speed").as_double();
        double angular_speed = this->get_parameter("angular_speed").as_double();

        float front = msg->ranges[msg->ranges.size() / 2];

        if (front < min_distance)
        {
            twist.angular.z = angular_speed;
            RCLCPP_WARN(this->get_logger(), "Obstacle detected! Turning...");
        }
        else
        {
            twist.linear.x = linear_speed;
            RCLCPP_INFO(this->get_logger(), "Moving forward");
        }

        publisher_->publish(twist);
    }

    rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr subscription_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Controller>());
    rclcpp::shutdown();
    return 0;
}