# Smart Home – BCA152 Laboratory Project

## About the Project

This repository contains our implementation and modifications of the Smart Home project for our **BCA152 laboratory activity**.

The project explores the development of an IoT-based Smart Home system using ESP32 microcontrollers, sensors, actuators, wireless communication, and the ESP RainMaker platform.

This is an **academic laboratory exercise** intended for learning and experimentation. It is not a commercial product or a production-ready home automation system.

## Project Overview

The laboratory implementation consists of two ESP32-based devices:

### Node 1 – Smart Plug

The Smart Plug demonstrates remote control of an electrical load through an ESP32 and relay module.

Features:
- Remote ON/OFF control through ESP RainMaker.
- Relay-based switching.
- Physical pushbutton for manual control.
- LED status indicator.
- Amazon Alexa integration.

### Node 2 – Multisensor

The Multisensor monitors environmental conditions using sensors connected to an ESP32.

Features:
- Temperature monitoring using DHT11.
- Humidity monitoring using DHT11.
- Light detection using an LDR digital output.
- DARK/BRIGHT status indication.
- OLED display for local sensor readings.
- LED indicator controlled by light conditions.
- Sensor data reporting through ESP RainMaker.

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main microcontroller |
| DHT11 | Temperature and humidity monitoring |
| LDR Module | Light detection |
| Single-channel Relay | Electrical load switching |
| OLED SSD1306 | Sensor data display |
| LED | Status indication |
| Pushbutton | Manual Smart Plug control |
| Resistors and jumper wires | Circuit connections |

## Software and Development Tools

- Visual Studio Code
- ESP-IDF
- C++
- FreeRTOS
- ESP RainMaker
- Git and GitHub
- Amazon Alexa

## Project Structure

```text
Smart-Home/
├── plug/                 # Node 1 – Smart Plug
├── multisensor/          # Node 2 – Multisensor
├── common/
│   └── ch9_common/       # Shared application components
├── components/           # External and supporting components
└── README.md
```

## Academic Purpose

This laboratory activity allows students to explore and apply concepts involving:

- ESP32 microcontroller programming.
- GPIO and peripheral interfacing.
- Sensor data acquisition.
- FreeRTOS task management.
- Wi-Fi connectivity and provisioning.
- ESP RainMaker cloud integration.
- IoT device monitoring and control.
- Basic smart home automation concepts.

## Acknowledgment and Reference

This laboratory implementation is based on concepts and examples from:

**Developing IoT Projects with ESP32 – Second Edition** by Vedat Ozan Oner, published by Packt.

Original reference repository:

https://github.com/PacktPublishing/Developing-IoT-Projects-with-ESP32-2nd-edition

Our implementation includes modifications and hardware adaptations for academic laboratory requirements.

## Disclaimer

This repository is intended solely for educational and laboratory purposes as part of our BCA152 coursework.

The implementation is a student learning project and should not be considered a certified, commercial, or production-ready smart home system.
