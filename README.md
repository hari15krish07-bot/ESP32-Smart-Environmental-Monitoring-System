# ESP32-Smart-Environmental-Monitoring-System
A complete IoT-based Environmental Monitoring System using ESP32, DHT22 sensor, Wi-Fi and MQTT protocol. The system collects real-time temperature and humidity data and transmits it to an MQTT broker for remote monitoring. Includes automatic network reconnection, sensor validation, and a foundation for a live web dashboard.
# ESP32 Smart Environmental Monitoring System

## Project Overview

The ESP32 Smart Environmental Monitoring System is an IoT-based project designed to monitor environmental conditions using an ESP32 microcontroller and DHT22 temperature and humidity sensor.

The system collects sensor readings and transmits the information through Wi-Fi using the MQTT communication protocol.

## Objectives

- Monitor real-time temperature and humidity.
- Establish wireless communication using ESP32.
- Transmit sensor readings using MQTT.
- Display environmental information on a web dashboard.
- Implement automatic Wi-Fi and MQTT reconnection.
- Consider device reliability and secure credential management.

## Hardware Requirements

- ESP32 Development Board
- DHT22 Temperature and Humidity Sensor
- Connecting wires
- USB power supply

## Software Requirements

- Arduino IDE
- Wokwi Simulator
- Arduino C++
- DHTesp Library
- PubSubClient Library
- MQTT Broker

## Communication Architecture

DHT22 Sensor → ESP32 → Wi-Fi → MQTT Broker → Web Dashboard

## Features

- Temperature monitoring
- Humidity monitoring
- MQTT-based communication
- Automatic network reconnection
- Sensor reading validation
- Device online/offline status
- Live dashboard integration

## MQTT Configuration

Broker: broker.hivemq.com

Port: 1883

Protocol: MQTT

## Simulation

The ESP32 and DHT22 sensor circuit can be tested using the Wokwi simulator.

## How to Run

1. Clone or download this repository.
2. Open the firmware project in Arduino IDE or Wokwi.
3. Install the required libraries.
4. Create a local secrets.h file using secrets.example.h as a template.
5. Configure Wi-Fi credentials.
6. Start the ESP32 simulation or upload the firmware.
7. Connect an MQTT client to view the published sensor data.
8. Run the web dashboard after completing its MQTT connection configuration.

## Security

Wi-Fi credentials are stored separately from the main firmware and excluded from GitHub using .gitignore.

The public MQTT broker is used for demonstration purposes only.

## Future Improvements

- Historical data storage
- Advanced dashboard visualizations
- MQTT over TLS
- Low-power operation
- Cloud-based monitoring

## Author

Developed as an Embedded Systems and IoT Capstone Project.

## License

This project is licensed under the MIT License.
