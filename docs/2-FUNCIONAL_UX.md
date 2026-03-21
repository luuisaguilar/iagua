# 2. Frente Funcional / UX — iAgua

## Flujos del Usuario (User Flows)
1.  **Configuración Inicial:** 
    *   Encendido de ESP32 → Configuración de WiFi/APN via Portal Cautivo → Verificación de conexión en Dashboard.
2.  **Operación Diaria:**
    *   Entrar a Dashboard → Ver resumen de humedad → Seleccionar zona → Activar/Desactivar riego.
3.  **Gestión de Alertas:**
    *   Recibir alerta de humedad baja (<30%) → Ver sugerencia de riego → Confirmar apertura.

## User Experience (UX)
*   **Experience Móvil:** El agricultor opera en el campo bajo el sol. El diseño debe tener alto contraste, botones grandes (target >44px) y tiempos de carga mínimos.
*   **Feedback Visual:** La transición del estado de la válvula debe ser inmediata en la UI (Optimistic UI update) y confirmarse cuando el ESP32 responda.

## Wireframes & Componentes
*   **Vistas Principales:**
    *   `Dashboard`: Resumen de todas las zonas (Cards con gauge de humedad).
    *   `Detalle de Zona`: Gráfico de últimas 24h, controles manuales y slider de umbral.
    *   `Historial`: Lista de eventos cronológicos (Riego manual vs automático).
    *   `Settings`: Configuración de MQTT, SIM y Alertas.

## Validaciones y Errores
*   **Estado Offline:** Si el nodo no envía heartbeat en 3 minutos, el dashboard debe mostrar la zona en "Gris/Offline" y deshabilitar controles.
*   **Errores de Red:** Mostrar "Reintentando conexión..." en lugar de un error fatal si el broker MQTT se desconecta temporalmente.
*   **Confirmación de Acción:** Antes de cerrar una válvula, si el riego lleva <5 min, preguntar: "¿Seguro que desea detenerlo tan pronto?".
