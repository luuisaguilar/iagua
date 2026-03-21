# Roadmap - iAgua

## Fase 1: Cimentación (MVP) - *Actualidad*
*   [x] Firmware base para ESP32 con SIM800L (2G).
*   [x] Soporte para SIM7600 (4G LTE).
*   [x] Dashboard web básico (HTML/JS) con control manual.
*   [x] Integración con HiveMQ Cloud via MQTT.

## Fase 2: Robustez y Persistencia (En progreso)
*   **Backend Node.js:** Servidor dedicado para gestión de dispositivos y persistencia.
*   **Base de Datos (TimescaleDB):** Almacenamiento de series temporales de humedad.
*   **Histórico Real:** Pantalla de historial conectada a la base de datos (no simulada).
*   **Seguridad:** Implementación de JWT para acceso al dashboard y certificados TLS en nodos.

## Fase 3: Automatización e IA (Próximamente)
*   **Riego Autónomo:** Lógica de control local en el ESP32 para fallos de red.
*   **Integración de Clima:** Ajuste de riego basado en pronóstico de lluvia (API OpenWeather).
*   **Multi-tenancy:** Soporte para múltiples usuarios y múltiples campos (Farm Management).

## Fase 4: Optimización y Escala
*   **App Móvil Nativa:** PWA o Flutter con notificaciones Push.
*   **Sensores de Flujo:** Medición precisa de litros consumidos.
*   **OTA (Over-the-Air):** Actualización remota masiva de firmwares.
