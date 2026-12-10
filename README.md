# Smart-Traffic-Signal-Control-Using-ESP8266-and-KiwisIoT
 IoT-based smart traffic signal control system using NodeMCU ESP8266, IR obstacle sensor, red, yellow, and green LED indicators with real-time traffic signal monitoring through KiwisIoT.
Smart Traffic Signal Control Using ESP8266 and KiwisIoT

About the Project

Smart Traffic Signal Control is an IoT-based project developed using NodeMCU ESP8266, an IR obstacle sensor, and three LED indicators.

The IR obstacle sensor detects the presence of a vehicle on the road and sends the detection signal to the NodeMCU ESP8266.

Based on the sensor input, the ESP8266 automatically controls the traffic signals using red, yellow, and green LEDs.

Green LED indicates GO.

Yellow LED indicates transition.

Red LED indicates STOP.

The system uses predefined timing intervals to control the traffic signal sequence. Vehicle detection and traffic signal status are transmitted through Wi-Fi to the KiwisIoT cloud platform for real-time monitoring.

Component Connections

Component

NodeMCU Pin

IR Sensor OUT

D5

Red LED (+)

D1

Yellow LED (+)

D2

Green LED (+)

D6

IR Sensor VCC

3V3

IR Sensor GND

GND

Common LED GND

GND

Important: Connect a separate 220Ω–330Ω resistor in series with each LED. Ensure the IR sensor output voltage does not exceed the ESP8266 GPIO limit of 3.3V.

Working Process

The IR obstacle sensor continuously detects vehicle presence.

NodeMCU ESP8266 receives the sensor signal.

Initially, the red LED turns ON, indicating STOP.

When a vehicle is detected, the green LED activates for a predefined duration.

After the green signal, the yellow LED activates during the transition period.

The red LED turns ON again after the yellow signal.

The system waits until the vehicle is no longer detected before accepting the next detection.

Vehicle detection and traffic signal status are transmitted to the KiwisIoT dashboard through Wi-Fi.

KiwisIoT Dashboard Output

The project connects to the KiwisIoT IoT platform for real-time monitoring.

Channel 0: Vehicle Detection (0 or 1)

Channel 1: Traffic Signal Status (0, 1, or 2)

Vehicle Detection:

0 – No Vehicle Detected

1 – Vehicle Detected

Traffic Signal Status:

0 – RED

1 – YELLOW

2 – GREEN

The dashboard helps users remotely monitor vehicle detection and current traffic signal conditions.

Project Applications

Smart traffic signal demonstrations

Single-road traffic monitoring

Smart city prototype development

Educational IoT projects

Vehicle presence monitoring

Automatic traffic signal control learning systems

Conclusion

This project demonstrates how IoT technology can be used to automate basic traffic signal operations.

By combining NodeMCU ESP8266, an IR obstacle sensor, and three LED indicators, the system detects vehicle presence and controls traffic signals automatically.

KiwisIoT provides cloud-based monitoring of vehicle detection and traffic signal status, making the project useful for understanding smart traffic management concepts.

This is an educational single-road prototype and is not intended for direct deployment on public roads.

Project Link

👉 https://www.hackster.io/prakatheesh2105/smart-traffic-signal-control-using-esp8266-kiwisiot-ee8af2

Learn More

Explore the KiwisIoT platform to connect your IoT devices and build your own real-time monitoring dashboards.

👉 https://kiwisiot.in/

Explore More Projects

Looking for more IoT project ideas? Visit the KiwisIoT Projects GitHub Repository to explore different project examples and implementations.

👉 https://github.com/Kiwistron/KiwisIoT-Projects
