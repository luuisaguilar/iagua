# PRD - iAgua: Sistema de Riego Inteligente IoT

## 1. Resumen del Producto
**iAgua** es una solución de riego inteligente diseñada para entornos agrícolas sin acceso a WiFi. Utiliza hardware basado en ESP32 con conectividad celular (2G/4G) para permitir el monitoreo y control remoto de válvulas de riego desde una interfaz web centralizada.

## 2. Objetivos y Visión
*   **Visión:** Digitalizar la gestión del agua en el agricultura para maximizar la eficiencia y reducir desperdicios.
*   **Objetivos Clave:**
    *   Proporcionar lectura de humedad en tiempo real con latencia menor a 5s.
    *   Permitir control manual remoto de válvulas desde cualquier lugar.
    *   Automatizar el riego basado en umbrales de humedad configurables.
    *   Monitorizar el consumo de datos celulares para control de costos.

## 3. Usuarios Objetivo
*   **Agricultores/Dueños de Campo:** Necesitan supervisar múltiples zonas y reducir costos operativos.
*   **Operadores de Riego:** Necesitan una herramienta rápida para abrir/cerrar válvulas sin desplazarse físicamente.

## 4. Requerimientos Funcionales
*   **Dashboard en Tiempo Real:** Visualización de humedad y estado de válvulas.
*   **Control Remoto:** Botones de apertura/cierre de válvulas via MQTT.
*   **Configuración de Umbrales:** Slider para definir cuándo activar el riego automáticamente.
*   **Historial de Eventos:** Registro de cada acción (quién riega, cuándo y por cuánto tiempo).
*   **Alertas:** Notificación de batería baja, humedad crítica o sistema offline.

## 5. Requerimientos No Funcionales
*   **Conectividad:** Debe operar sobre redes GSM (2G/4G) inestables.
*   **Seguridad:** Comunicación cifrada TLS 1.2. Timeouts de seguridad para evitar dejar válvulas abiertas por error.
*   **Bajo Consumo:** Optimización de envío de datos (MQTT) para no exceder 100MB/mes.

## 6. Criterios de Éxito
*   Reducción del 20% en el consumo de agua en los primeros 3 meses.
*   Uptime de los nodos >98% en condiciones climáticas estándar.
