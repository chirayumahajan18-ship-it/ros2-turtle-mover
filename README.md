# ROS 2 Turtle Mover

My first ROS 2 (Lyrical) C++ nodes for turtlesim, built on Ubuntu 26.04.

- mover_bounce.cpp: reads /turtle1/pose and turns away from the walls
- mover.cpp: moves the turtle in a square using a timer

Build: colcon build, then ros2 run turtle_mover mover
