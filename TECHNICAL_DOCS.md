# Technical Documentation - iAgua

## 📡 Architecture Overview

iAgua uses a Hub-and-Spoke architecture where multiple ESP32 "nodes" (Irrigation Zones) communicate with a central MQTT Broker (HiveMQ Cloud). The web dashboard acts as an administration interface, subscribing to sensor data and publishing control commands.

### 🔄 Communication Flow
1.  **Node** reads soil moisture via ADC.
2.  **Node** publishes JSON payload to MQTT via GPRS/LTE.
3.  **Dashboard** receives data and updates UI in real-time.
4.  **User** clicks "Encender riego" on Dashboard.
5.  **Dashboard** publishes command to the node's command topic.
6.  **Node** receives command, activates Relay, and confirms state change.

## 🔌 Hardware Connections

### ESP32 + SIM800L (2G)
| ESP32 Pin | SIM800L Pin | Description |
| :--- | :--- | :--- |
| GPIO 17 (TX2) | RX | Serial Communication |
| GPIO 16 (RX2) | TX | Serial Communication |
| GND | GND | Common Ground |
| 5V (Ext) | VCC | 4.2V - 5V (2A Peak) |

### ESP32 + SIM7600 (4G)
| ESP32 Pin | SIM7600 Pin | Description |
| :--- | :--- | :--- |
| GPIO 17 (TX2) | RXD | Serial Communication |
| GPIO 16 (RX2) | TXD | Serial Communication |
| GPIO 5 | PWRKEY | Power Control Pulse |
| GND | GND | Common Ground |

### Peripherals
- **Sensor**: GPIO 34 (ADC1_6)
- **Relay**: GPIO 26
- **Status LED**: GPIO 2

## 🧬 MQTT Topic Structure

All topics follow the pattern: `[FARM_ID]/[DEVICE_ID]/[SUBTOPIC]`

| Topic | Direction | Payload Example |
| :--- | :--- | :--- |
| `campo/z1/humedad` | Node → Broker | `{"valor": 65, "unidad": "%", "device": "z1"}` |
| `campo/z1/estado` | Node → Broker | `{"valvula": "abierta", "device": "z1"}` |
| `campo/z1/valvula/cmd` | Broker → Node | `{"accion": "abrir"}` |
| `campo/gateway/conexion` | Node → Broker | `{"online": true, "rssi": 21, "valvula": "cerrada"}` |

## 🧪 Calibration & Tuning

### Soil Moisture Sensor
Sensors vary by manufacturer. To calibrate:
1.  Run the code and monitor `Serial RAW` values in air (**SENSOR_MIN**).
2.  Submerge the sensor in water and monitor values (**SENSOR_MAX**).
3.  Update these constants in the `.ino` file:
    ```cpp
    #define SENSOR_MIN 2800 // Dry
    #define SENSOR_MAX 1200 // Wet
    ```

### Power Management (SIM7600)
The SIM7600 is power-hungry. If the module restarts during connection, ensure your power supply provides at least **2A continuous (3A peak)**. Adding a 1000µF capacitor across the module's VCC/GND can help stabilize voltage.

## 📊 Data Consumption
- **Heartbeat**: 1KB every minute (~43MB/month).
- **Sensor Data (5 min interval)**: ~0.5KB (~4.3MB/month).
- **Total Estimated**: ~50MB per node/month.
