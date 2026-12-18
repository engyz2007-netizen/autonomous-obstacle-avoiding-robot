# Autonomous Obstacle Avoiding Robot

## Project Overview
An autonomous obstacle-avoiding robot built using Arduino Uno, an L293D motor driver, three ultrasonic sensors, and two DC motors.

The robot detects obstacles and selects a direction based on the available space.

## Components
- Arduino Uno
- L293D Motor Driver
- 3 Ultrasonic PING))) Sensors
- 2 DC Motors

## Pin Connections

| Component | Arduino Pin |
|---|---|
| Front Sensor | D7 |
| Right Sensor | D10 |
| Left Sensor | D11 |
| Motor 1 Enable | D5 |
| Motor 1 Input 1 | D4 |
| Motor 1 Input 2 | D3 |
| Motor 2 Enable | D6 |
| Motor 2 Input 1 | D2 |
| Motor 2 Input 2 | D8 |

## How It Works
1. The robot reads distance measurements from its sensors.
2. It moves forward when the path is clear.
3. When an obstacle is detected, it stops and moves backward.
4. It compares the right and left distances.
5. It turns toward the side with more available space.
6. If both sides are blocked, it attempts a turning maneuver.

## Technologies
- C++
- Arduino IDE
- Tinkercad Circuits
- Ultrasonic Sensors
- Motor Control

## Testing
The project was tested in Tinkercad Circuits using different obstacle-distance scenarios, including:
- Clear path.
- Obstacle on the front.
- Choosing the right direction.
- Choosing the left direction.
- Both sides blocked.
- Changing obstacle distances during simulation.

 ## Project Circuit

![Autonomous Robot Circuit](robot-circuit.png)

## Author
Computer and Systems Engineering Student

**Project Type:** Robotics & Automation
