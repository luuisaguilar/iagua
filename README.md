# iAgua — Smart Irrigation System

**iAgua** is a professional-grade smart irrigation solution designed for agricultural environments where standard WiFi connectivity is unavailable. Using ESP32 microcontrollers and cellular technology (2G/4G), it allows farmers to monitor soil moisture and control irrigation valves remotely from any device.

![iAgua Dashboard](file:///c:/Users/Usuario/Desktop/iagua/iagua.html)

## 🌟 Features

- **Real-time Monitoring**: Track soil moisture levels across different zones.
- **Remote Control**: Open or close irrigation valves manually from the web dashboard.
- **Cellular Connectivity**: Reliable data transmission via SIM800L (2G) or SIM7600 (4G LTE).
- **MQTT Based**: Low-bandwidth, high-reliability communication using HiveMQ Cloud.
- **Smart Thresholds**: Automate irrigation based on configurable soil moisture percentages.
- **Data Usage Tracking**: Integrated monitoring of SIM card data consumption to prevent unexpected costs.
- **Historical Logs**: Review past irrigation events and volume usage.

## 🛠️ Hardware Requirements

- **Microcontroller**: ESP32 (DevKit V1 or similar).
- **Cellular Module**: 
    - **SIM800L** (for 2G coverage)
    - **SIM7600** (for 4G LTE coverage, recommended for future-proofing).
- **Sensor**: Capacitive Soil Moisture Sensor (v1.2 or higher).
- **Actuator**: 12V Solenoid Valve.
- **Relay**: 5V Relay module.
- **Power**: 
    - 5V 3A (for ESP32 and cellular module).
    - 12V 2A (for solenoid valve).

## 🚀 Quick Start

1.  **MQTT Setup**: Create a free cluster on [HiveMQ Cloud](https://www.hivemq.com/mqtt-cloud-broker/) and note down your broker URL, username, and password.
2.  **Firmware Configuration**: 
    - Open `iagua_esp32.ino` (2G) or `iagua_esp32_sim7600.ino` (4G) in Arduino IDE.
    - Update the `APN`, `BROKER`, `MQTT_USER`, and `MQTT_PASS` variables with your credentials.
3.  **Upload**: Select "ESP32 Dev Module" and upload the code.
4.  **Web Dashboard**: 
    - Open `iagua.html` in any browser.
    - Configure the MQTT settings in the "Configuración" tab to connect to your HiveMQ cluster.

## ⚙️ Configuration

The system uses a hierarchical MQTT topic structure:
- `campo/[ZONE_ID]/humedad`: Publishes raw and percentage moisture data.
- `campo/[ZONE_ID]/estado`: Publishes the current state of the valve (open/closed).
- `campo/[ZONE_ID]/valvula/cmd`: Receives JSON commands like `{"accion": "abrir"}` or `{"accion": "cerrar"}`.

---

## 📂 Project Orchestration
Detailed project planning across different fronts (Strategic, Technical, UX, etc.) can be found in the [ORCHESTRACION.md](file:///c:/Users/Usuario/Desktop/iagua/ORCHESTRACION.md) file.

For detailed pinouts and technical architecture, please refer to [TECHNICAL_DOCS.md](file:///c:/Users/Usuario/Desktop/iagua/TECHNICAL_DOCS.md).
