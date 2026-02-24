# mini_robot

A simple **ROS 2 distributed mini robot control system** with simulated sensors, obstacle avoidance, and visualization. Perfect for learning ROS 2, DDS, and real-time robotics control.

---

## Features

- Fake laser scanner publishing `/scan` data  
- Controller node subscribing to `/scan` and publishing `/cmd_vel`  
- Obstacle detection and automatic turning  
- Visualizer node for real-time console or RViz visualization  
- Launch system for easy multi-node startup  
- Fully modular and extensible  

---

## Dependencies

- ROS 2 Humble (or compatible ROS 2 distro)  
- `rclcpp`, `sensor_msgs`, `geometry_msgs`  
- `tf2_ros` for frame transforms (optional but recommended)  

---

## Installation

Clone the repository and build with `colcon`:

```bash
git clone <your-repo-url>
cd ROS2_project
colcon build
source install/setup.bash
ros2 launch mini_robot mini_robot.launch.py
```

| Node Name        | Function                                  | Topics         |
| ---------------- | ----------------------------------------- | -------------- |
| `fake_sensor`    | Publishes simulated laser scan            | `/scan`        |
| `controller`     | Subscribes to `/scan`, publishes commands | `/cmd_vel`     |
