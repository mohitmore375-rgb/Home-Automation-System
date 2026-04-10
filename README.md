# Home Automation System

An IoT-based **Home Automation System** designed to bridge the gap between traditional electrical appliances and modern smart control. This project leverages the **ESP32** and **Raspberry Pi** to provide a robust, scalable, and real-time solution for remote appliance management and environment monitoring.

---

##  Overview
This system allows users to control home appliances (like lights and fans) remotely over Wi-Fi. By utilizing the **MQTT protocol**, it ensures low-latency communication and real-time state updates. The project transitions from a prototype on a breadboard to a professional, custom-designed **PCB**, ensuring stability and safety for high-voltage switching.

##  Key Features
* **Dual-Controller Architecture:** Uses ESP32 as the edge node for appliance control and Raspberry Pi as the central hub/MQTT broker.
* **Real-Time Control:** Implements MQTT for instantaneous device switching and status monitoring via a mobile or web interface.
* **Context-Aware Automation:** Integrated with **Temperature** and **PIR Motion** sensors to automate lighting and cooling based on room occupancy and climate.
* **Custom PCB Design:** A professional-grade control unit designed in **Altium Designer**, featuring isolated high-voltage relay traces and a compact component layout.
* **Scalable Framework:** The Wi-Fi-based architecture allows for the easy addition of more ESP32 nodes throughout a home.

##  Tech Stack
| Category                   | Technology                                   |
| :---                       | :---                                         |
| **Microcontrollers**       | ESP32, Raspberry Pi                          |
| **Communication**          | MQTT, Wi-Fi, I2C                             |
| **Design Tools**           | Altium Designer (PCB Layout & Schematics)    |
| **Languages**              | C++, Python                                  |
| **Peripherals**            | 3-Channel Relay Module, DHT11/22, PIR Sensor |

##  Hardware Architecture
1.  **Central Hub (Raspberry Pi):** Runs the **Mosquitto MQTT Broker** and handles logic for automation rules via Python scripts.
2.  **Control Node (ESP32):** Connects to the Wi-Fi, subscribes to MQTT topics, and drives the relay bank to toggle AC loads.
3.  **Sensor Array:** Provides environmental feedback (Temperature/Motion) to the system to trigger "Smart Scenes."

##  PCB Design
The heart of the project is a custom-designed PCB created in **Altium Designer**.
* **Optocoupler Isolation:** Included to protect the ESP32 microcontroller from high-voltage spikes and noise.
* **Optimized Power Plane:** Dedicated power rails for 3.3V (ESP32) and 5V (Relay coils).
* **Compact Form Factor:** Designed to fit into standard electrical junction boxes for practical home installation.

##  Project Structure
```text
├── Firmware/
│   └── main.cpp           # ESP32 Arduino code for MQTT & GPIO control
├── Scripts/
│   ├── automation_engine.py # Python logic running on Raspberry Pi
│   ├── test_control.py      # Debugging script for manual relay toggle
│   └── requirements.txt     # Python dependencies
├── Hardware/
│   ├── Schematics/         # PDF version of the circuit diagram
│   └── Gerber/             # Manufacturing files for the PCB
└── Assets/                 # Images and project photos