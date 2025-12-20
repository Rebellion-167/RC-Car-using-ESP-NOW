# ESP32 ESP-NOW Remote Controlled Robot
This project demonstrates a wireless remote-controlled robot car using two ESP32 boards communicating via ESP-NOW. 
## About ESP-NOW
ESP-NOW is a lightweight, connectionless wireless communication protocol developed by Espressif for ESP32 and ESP8266 devices. It allows multiple devices to exchange small amounts of data directly with each other without requiring a WiFi router or internet connection. ESP-NOW offers very low latency, low power consumption, and reliable peer-to-peer communication.
## Working Principle
One ESP32 acts as a transmitter with push buttons for directional control, while the other ESP32 acts as a receiver mounted on the robot and controls the motors through an H-bridge motor driver. The transmitter sends single-character commands only when the button state changes, ensuring fast and efficient wireless communication. The receiver processed these commands in real time to move the robot forward, backward, left, right or stop.
## Hardware Used
This project uses two ESP32 development boards, an L298N motor driver, a DC motor-based robot chassis, push buttons for control input, jumper wires and an external power supply for the motors.

&copy; Barnik Chakraborty
