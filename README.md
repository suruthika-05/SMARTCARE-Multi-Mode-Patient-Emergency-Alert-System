SMARTCARE – Multi-Mode Patient Emergency Alert System

SMARTCARE is a multi-mode patient emergency alert system designed to help patients request assistance in hospitals through different input methods. It combines manual push-button alerts, predefined voice commands, and basic health monitoring.

The system uses two ESP32 development boards to communicate between the patient unit and nurse station using ESP-NOW wireless communication.

Objectives

- To provide multiple ways for patients to request emergency assistance.
- To recognise predefined voice commands using the VC02 module.
- To monitor pulse rate and SpO₂ using the MAX30102 sensor.
- To transmit patient information wirelessly to the nurse station.
- To display alerts and sensor readings using an OLED display.

Key Features

- Manual emergency alert using a push button.
- Voice-command recognition using VC02.
- Pulse-rate and SpO₂ monitoring using MAX30102.
- Wireless communication using ESP-NOW.
- Nurse-station monitoring using OLED.
- LED and buzzer alert indication.

Hardware Requirements

- ESP32 Development Boards (2)
- MAX30102 Sensor
- VC02 Voice Recognition Module
- OLED Displays (0.96-inch I2C)
- Push Button
- LEDs
- Active Buzzers
- Power Supply and Connecting Wires

Software Requirements

- Arduino IDE
- Embedded C/C++
- ESP-NOW Communication Protocol

Working Principle

1. The patient provides input through a push button or predefined voice command.
2. The MAX30102 sensor collects pulse-rate and SpO₂ readings.
3. The patient-side ESP32 processes the available information.
4. Data is transmitted to the nurse-station ESP32 using ESP-NOW.
5. The nurse station displays received information through an OLED display.
6. LED and buzzer indicators provide additional alert notifications.

Implementation Status

- MAX30102 sensor monitoring – Implemented.
- ESP-NOW communication – Implemented.
- Nurse-station OLED display – Implemented.
- Push-button alert – Partially implemented.
- VC02 voice recognition – Partially implemented.
- LED and buzzer indication – Partially implemented.

Future Enhancements

- Complete integration of all alert functions.
- Improve voice recognition accuracy.
- Add alert acknowledgement and retry mechanisms.
- Improve wireless communication reliability.
- Enhance system safety and usability.

Safety Disclaimer

SMARTCARE is an educational prototype and is not a certified medical device. Its sensor readings and alerts must not be used for medical diagnosis or emergency-care decisions.