# Mapa de Módulos - iAgua

## 1. Módulo de Edge (Firmware)
*   **Gestor de Conectividad:** Manejo de SIM800L/SIM7600 y APN.
*   **Lógica de Sensorica:** Lectura de humedad analógica + mapeo a porcentaje.
*   **Actuación (Válvula):** Control de relay para solenoide con seguridad por tiempo.
*   **Cliente MQTT:** Pub/Sub para comunicación con el broker.
*   **Heartbeat/Diagnóstico:** Reporte de señal (dBm) y estado de salud.

## 2. Módulo de Dashboard (Frontend)
*   **Dashboard View:** Grid dinámico de tarjetas de zona.
*   **Zone Detail View:** Gráficas (Chart.js) y controles específicos.
*   **Configuración:** Panel para editar umbrales y credenciales de red.
*   **Auth Wrapper:** Manejo de sesiones y redirección al login.

## 3. Módulo de Ingesta (Backend)
*   **MQTT Listener:** Servicio "always-on" para capturar mensajes.
*   **Normalizador de Datos:** Validación de JSON antes de guardar en DB.
*   **Base de Datos:** Almacenamiento de lecturas y eventos.

## 4. Módulo de API (Backend)
*   **Servicio de Dispositivos:** Gestión de metadatos de los nodos (nombres, zonas).
*   **Servicio de Histórico:** Consultas optimizadas de mediciones.
*   **Command Proxy:** Intermediario para enviar comandos MQTT desde HTTP.
