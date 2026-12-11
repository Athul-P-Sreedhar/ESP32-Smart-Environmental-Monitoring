### UpStartInterns – Embedded Systems and IoT Internship
**Task 04: Capstone Project**

---

## 1. Project Overview

The **Smart Environmental Monitoring System** is an IoT-based project developed using an ESP32 microcontroller.

The system monitors environmental conditions such as temperature, humidity, and light intensity using sensors. The collected data is transmitted wirelessly through Wi-Fi using the MQTT protocol and displayed on a real-time web dashboard.

The project also includes an LED indicator that responds automatically to changes in light intensity.

## 2. Objectives

- Monitor temperature and humidity.
- Measure surrounding light intensity.
- Automatically control an LED based on light conditions.
- Transmit sensor data using Wi-Fi.
- Implement MQTT communication.
- Display real-time sensor readings on a web dashboard.
- Develop a complete IoT system from device to dashboard.

## 3. Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main microcontroller |
| DHT22 | Temperature and humidity measurement |
| LDR Sensor Module | Light intensity detection |
| LED | Visual output indicator |
| 220Ω resistor | LED current limiting |

## 4. Software and Technologies

- Wokwi – Circuit simulation
- Arduino IDE – Firmware development
- Embedded C++ – ESP32 programming
- Wi-Fi – Wireless connectivity
- MQTT – Communication protocol
- EMQX – MQTT broker
- HTML – Dashboard structure
- CSS – Dashboard styling
- JavaScript – Dashboard functionality
- GitHub – Project documentation and source code management

## 5. Circuit Connections

| Component | ESP32 Connection |
|---|---|
| DHT22 VCC | 3V3 |
| DHT22 GND | GND |
| DHT22 DATA | GPIO 4 |
| LDR VCC | 3V3 |
| LDR GND | GND |
| LDR AO | GPIO 34 |
| LED Anode | GPIO 2 through 220Ω resistor |
| LED Cathode | GND |

## 6. System Architecture

The project follows this communication flow:

```text
     DHT22 SENSOR
           |
           |
      LDR SENSOR
           |
           v
      ESP32 DEVICE
           |
       Wi-Fi
           |
           v
      MQTT BROKER
           |
           v
    WEB DASHBOARD
           |
           v
  REAL-TIME MONITORING
```


## 7. Working Principle

1. The DHT22 sensor measures the surrounding temperature and humidity.
2. The LDR sensor module measures the ambient light level.
3. The ESP32 reads the sensor values.
4. The ESP32 processes the readings and controls the LED according to the light threshold.
5. Sensor data is transmitted to the MQTT broker through Wi-Fi.
6. The web dashboard receives the MQTT messages.
7. Temperature, humidity, light intensity, and LED status are displayed on the dashboard.
8. Historical readings are represented using a graph.

## 8. Dashboard Features

- Real-time temperature display.
- Real-time humidity display.
- Light intensity monitoring.
- LED status indication.
- MQTT connection status.
- Historical sensor data visualization.
- Automatic dashboard updates.

## 9. Power and Reliability Considerations

- Uses a suitable regulated 3.3V supply for the sensors.
- Uses a current-limiting resistor with the LED.
- Uses periodic sensor readings to reduce unnecessary processing.
- Includes Wi-Fi reconnection handling.
- Includes MQTT reconnection handling.
- Uses a five-second publishing interval in the demonstration firmware.


## 10. Simulation and Testing

The project is developed and tested using the Wokwi ESP32 simulator.


## 11. Expected Outcome

The expected outcome is a complete IoT-based environmental monitoring system that collects environmental data, transmits it wirelessly using MQTT, and displays the readings through a web dashboard.


## 12. Conclusion

This capstone project demonstrates the integration of embedded systems, sensors, wireless communication, MQTT, and web technologies to develop a complete IoT environmental monitoring solution.

**Internship:** UpStartInterns  
**Domain:** Embedded Systems and IoT  
**Assignment:** Task 04 – Capstone Project  
**Simulation Platform:** Wokwi
