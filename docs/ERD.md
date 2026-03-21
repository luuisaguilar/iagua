# ERD / DBML - iAgua

## Diagrama de Entidad-Relación (Relacional)

```mermaid
erDiagram
    USERS ||--o{ FARMS : "pertenece a"
    FARMS ||--o{ DEVICES : "contiene"
    DEVICES ||--o{ MOISTURE_LOGS : "registra"
    DEVICES ||--o{ IRRIGATION_EVENTS : "ejecuta"

    USERS {
        int id PK
        string username
        string email
        string password_hash
    }

    FARMS {
        int id PK
        int user_id FK
        string name
        string location
    }

    DEVICES {
        string id PK "Device Serial Number"
        int farm_id FK
        string name "Zona Norte, etc"
        string hardware_ver "2G, 4G"
        int moisture_threshold "Umbral para auto-riego"
        bool is_active
        timestamp last_seen
    }

    MOISTURE_LOGS {
        int id PK
        string device_id FK
        timestamp ts 
        int value "Humedad %"
        int rssi "Señal dBm"
    }

    IRRIGATION_EVENTS {
        int id PK
        string device_id FK
        string type "manual, auto, sched"
        timestamp start_at
        timestamp end_at
        string status "completed, failed"
        float volume_est "Litros estim."
    }
```
