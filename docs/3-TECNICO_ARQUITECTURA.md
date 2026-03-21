# 3. Frente Técnico / Arquitectura — iAgua

## Stack Tecnológico
*   **Edge:** ESP32 (C++/Arduino), TinyGSM, PubSubClient.
*   **Connectivity:** MQTT (HiveMQ Cloud - TLS 1.2).
*   **Frontend:** React (Vite) + TailwindCSS + Chart.js.
*   **Backend (Propuesto):** Node.js (NestJS) + Fastify (Alto rendimiento).
*   **Base de Datos:** PostgreSQL (Relacional) + TimescaleDB (Métricas de humedad).
*   **Cloud:** AWS (Lambda/EC2) o DigitalOcean (App Platform).

## Arquitectura Lógica
```mermaid
graph TD
    subgraph "Nodos en Campo"
        ESP_2G[ESP32 + SIM800L]
        ESP_4G[ESP32 + SIM7600]
    end
    
    subgraph "Infrastructure"
        MQTT[HiveMQ Cloud Broker]
    end
    
    subgraph "Backend Services"
        Ingestor[Listener MQTT]
        API[REST API]
        DB[(TimescaleDB)]
    end
    
    subgraph "Frontend"
        Web[Dashboard React]
    end

    ESP_2G -->|Pub/Sub| MQTT
    ESP_4G -->|Pub/Sub| MQTT
    MQTT <-->|Sub| Ingestor
    Ingestor -->|Write| DB
    API -->|Read| DB
    Web -->|JSON| API
    Web <-->|Control RTC| MQTT
```

## Modelo de Datos (ERD Simplificado)
*   **Farms (Campos):** `id, name, location, user_id, config_json`.
*   **Devices (Nodos):** `id, farm_id, hardware_version (2G/4G), last_seen, thresh_config`.
*   **Moisture_Logs:** `device_id, ts, value, rssi`.
*   **Irrigation_Events:** `id, device_id, type (manual/auto), start_ts, end_ts, vol_est`.

## Seguridad e Integridad
*   **Auth:** JWT para la API del Dashboard.
*   **Device Security:** Autenticación por ID de cliente único y contraseña en MQTT (TLS).
*   **Observabilidad:** Integración con Sentry (frontend) y Prometeos/Grafana (Backend/Nodos) para alertas de caída de sistema.
