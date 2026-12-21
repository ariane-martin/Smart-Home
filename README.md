# BCA152 – Smart Home Laboratory Project

## Smart Home System Using ESP32 and ESP RainMaker

**Course:** BCA152 – Internet of Things  
**Project:** Smart Home System  
**Platform:** ESP32  
**Development Framework:** ESP-IDF  
**Repository:** Smart-Home

---

## 1. Introduction

The Smart Home Laboratory Project demonstrates the implementation of an IoT-based home automation system using ESP32 microcontrollers. The project integrates hardware components, sensors, wireless connectivity, and cloud-based device control to demonstrate how smart home devices can be monitored and controlled.

The system consists of two main nodes:

- **Node 1 – Smart Plug:** A remotely controlled plug system using ESP32, a relay module, ESP RainMaker, and Amazon Alexa integration.
- **Node 2 – Multisensor:** An environmental monitoring system that measures temperature, humidity, and light conditions, with readings displayed through an OLED screen.

The project also incorporates a physical manual control button for the Smart Plug, providing users with an alternative way to operate the device without relying entirely on a mobile application or voice commands.

## 2. Objectives

The project aims to:

1. Develop an IoT-based Smart Home system using ESP32.
2. Implement wireless monitoring and control using ESP RainMaker.
3. Integrate Amazon Alexa for voice-controlled operation of the Smart Plug.
4. Implement a physical pushbutton for convenient manual control.
5. Monitor environmental conditions using temperature, humidity, and light sensors.
6. Display sensor readings through an OLED display.
7. Understand the integration of hardware, firmware, cloud services, and IoT applications.

## 3. Materials and Components Used

### 3.1 Node 1 – Smart Plug

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main microcontroller |
| HW-482 Single-Channel Relay Module (5V) | Electrically controlled switching |
| Status LED | Indicates the plug's operating state |
| 220Ω Resistor | Limits LED current |
| Pushbutton | Manual ON/OFF control |
| Jumper Wires | Hardware connections |
| USB Cable | Power and firmware uploading |

**Pin Configuration**

| Component | ESP32 GPIO |
|---|---|
| Relay Signal | GPIO19 |
| Status LED | GPIO2 |
| Manual Pushbutton | GPIO23 |

The pushbutton uses the ESP32 internal pull-up configuration, with the other button terminal connected to GND.

### 3.2 Node 2 – Multisensor

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main microcontroller |
| DHT11 Sensor | Temperature and humidity monitoring |
| LDR Digital Output Module | Detects bright and dark conditions |
| OLED SSD1306 (128×64) | Displays sensor readings |
| LED | Indicates light-condition status |
| Jumper Wires | Hardware connections |
| USB Cable | Power and firmware uploading |

**Pin Configuration**

| Component | ESP32 GPIO |
|---|---|
| DHT11 Data | GPIO4 |
| LDR Digital Output | GPIO27 |
| LED | GPIO18 |
| OLED SDA | GPIO21 |
| OLED SCL | GPIO22 |

The LDR module provides a digital output, allowing the system to identify DARK and BRIGHT conditions rather than measure numerical light intensity.

## 4. Software and Development Tools

The following software and platforms were used:

| Software / Platform | Purpose |
|---|---|
| Visual Studio Code | Development environment |
| ESP-IDF | ESP32 development framework |
| ESP-IDF CMake | Project configuration and build system |
| ESP RainMaker | Cloud-based device monitoring and control |
| Amazon Alexa | Voice-controlled Smart Plug operation |
| ESP RainMaker Mobile Application | Device provisioning and remote control |
| Git and GitHub | Version control and project repository |
| C++ | Firmware development |

## 5. System Implementation and Methodology

### 5.1 Node 1 – Smart Plug Implementation

The Smart Plug was developed using an ESP32 microcontroller connected to a single-channel relay module and a status LED.

The relay serves as the electronically controlled switch, while the LED provides a visual indication of the current operating state.

The firmware was configured to communicate with ESP RainMaker, allowing users to remotely control the Smart Plug through the mobile application.

The implementation includes:

1. Configuring the ESP32 and required GPIO pins.
2. Connecting the relay module and status LED.
3. Implementing the relay ON/OFF control logic.
4. Integrating ESP RainMaker for remote device control.
5. Testing the device through the mobile application.
6. Integrating Amazon Alexa for voice commands.
7. Adding a physical pushbutton for manual operation.

### 5.2 ESP RainMaker Integration

ESP RainMaker was used to connect the Smart Plug to a cloud-based IoT platform.

Through the ESP RainMaker mobile application, users can:

- View the registered Smart Plug.
- Remotely turn the relay ON or OFF.
- Monitor the device's operating state.
- Control the device without physically pressing the button.

This integration demonstrates how an ESP32-based device can be managed remotely through an IoT cloud platform.

### 5.3 Amazon Alexa Integration

Amazon Alexa was integrated to provide voice-controlled operation of the Smart Plug.

This feature allows users to control the device using voice commands instead of manually opening the mobile application.

The integration provides an additional method of interaction and demonstrates the use of voice assistants in smart home automation.

### 5.4 Additional Feature: Physical Manual Button

Aside from mobile application and voice control, we added a physical pushbutton to the Smart Plug.

**Reason for adding the manual button:**

We wanted the device to be more convenient and accessible. Users should not always need an internet connection, mobile phone, or voice assistant just to operate the Smart Plug.

The manual button provides direct physical ON/OFF control.

Its operation is synchronized with the relay and status LED, allowing the user to switch the device locally while maintaining the remote-control functionality.

The Smart Plug therefore supports three control methods:

1. ESP RainMaker mobile application.
2. Amazon Alexa voice commands.
3. Physical pushbutton.

### 5.5 Node 2 – Multisensor Implementation

The Multisensor node was developed to monitor environmental conditions.

It uses a DHT11 sensor to measure temperature and humidity, while an LDR digital output module detects whether the surrounding environment is dark or bright.

The OLED display presents the collected sensor information.

The implementation includes:

1. Configuring the ESP32 GPIO and I2C connections.
2. Connecting and initializing the DHT11 sensor.
3. Reading temperature and humidity values.
4. Reading the LDR digital output.
5. Identifying DARK and BRIGHT conditions.
6. Displaying the readings through the OLED screen.
7. Integrating the sensor node with ESP RainMaker.

The system uses separate FreeRTOS tasks for sensor acquisition and display updates, with a queue for transferring sensor data between tasks.

## 6. Testing and Results

### 6.1 Smart Plug Testing

The Smart Plug was tested to verify its switching functionality and control methods.

| Test | Expected Result |
|---|---|
| Relay ON | Relay switches ON and status LED indicates ON |
| Relay OFF | Relay switches OFF and status LED indicates OFF |
| ESP RainMaker control | Device responds to remote ON/OFF commands |
| Amazon Alexa control | Device responds to voice commands |
| Physical button | Button toggles the relay and status LED |
| Control-state synchronization | Relay and LED reflect the selected operating state |

### 6.2 Multisensor Testing

The Multisensor was tested to verify its sensor readings and display functionality.

The observed sensor readings included:

- Temperature: 31°C
- Humidity: 67%
- Light condition: BRIGHT

The OLED successfully displayed the environmental readings.

The ESP32 Multisensor firmware also compiled successfully.

### 6.3 Overall Results

The laboratory implementation demonstrated the use of ESP32 devices for smart home applications.

The Smart Plug demonstrated remote control, voice control, and manual physical operation. The Multisensor demonstrated environmental monitoring and local OLED display functionality.

## 7. Problems Encountered and Troubleshooting

During development and implementation, several challenges were encountered.

### 7.1 ESP-IDF Configuration and Build Issues

Project configuration and component dependencies required careful management.

CMake configuration was used to identify the required ESP-IDF components and their respective directories.

The shared component structure was also organized to make the repository easier to maintain.

### 7.2 Sensor and Display Integration

The Multisensor required proper configuration of the DHT11, LDR module, and OLED display.

The LDR module provided only a digital output, so the system was implemented to identify DARK and BRIGHT conditions instead of displaying numerical light-intensity measurements.

### 7.3 ESP RainMaker Integration

During RainMaker integration, device provisioning and cloud-related functionality required additional attention.

A provisioning QR code was not displayed during one of the Multisensor tests. A work-queue warning was also observed:

`esp_rmaker_work_queue: Cannot enqueue function as Work Queue hasn't been created`

These observations were documented during troubleshooting and should be distinguished from the successful local sensor and OLED tests.

### 7.4 Improving Device Convenience

Initially, the Smart Plug relied on remote control through ESP RainMaker.

To improve accessibility and convenience, a physical pushbutton was added. This allowed direct local operation without requiring the user to depend entirely on the mobile application or Alexa.

## 8. Project Limitations

The implemented system has the following limitations:

- The LDR module used in the Multisensor provides digital DARK/BRIGHT detection rather than numerical light-intensity readings.
- The Smart Plug and Multisensor operate as separate nodes; automatic communication between them was not implemented.
- The relay demonstration used a low-voltage setup rather than a household mains-powered appliance.
- Remote and voice-control functionality depends on the required network and cloud services.

## 9. Conclusion

The BCA152 Smart Home Laboratory Project successfully demonstrates the development of an IoT-based home automation and environmental monitoring system using ESP32.

The Smart Plug integrates ESP RainMaker and Amazon Alexa, providing remote and voice-controlled operation. The addition of a physical pushbutton further improves convenience by allowing direct manual control.

Meanwhile, the Multisensor demonstrates environmental monitoring through temperature, humidity, and light-condition detection, with information presented through an OLED display.

Throughout the laboratory activities, the project provided practical experience in ESP32 programming, hardware interfacing, ESP-IDF development, FreeRTOS task management, IoT cloud integration, voice assistant integration, and GitHub-based project management.

The completed repository contains the project source code, shared components, and supporting documentation for future reference.

---

## 10. Video Documentation

The following Google Drive folder contains the video documentation of the BCA152 Smart Home Laboratory Project.

**Video Documentation:** 

[Watch the Smart Home Laboratory Video Documentation](https://drive.google.com/drive/folders/1VihNPpuaqAVMiPBuPEY_Pad0Dvgg35ZT?usp=sharing)

The video demonstrates the laboratory implementation, including the Smart Plug, Multisensor, hardware setup, software development, and ESP RainMaker integration.

---

*BCA152 – Smart Home Laboratory Project*  
*Developed for academic and laboratory purposes.*
