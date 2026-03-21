# Plan de Release - iAgua

## Versión v1.0.0 (General Availability)

### 1. Preparación (T-Minus 1 semana)
*   Congelar código (No nuevas features).
*   Revisar auditoría de seguridad básica (Puertos abiertos, TLS).
*   Preparar infraestructura de producción en HiveMQ y AWS.

### 2. Despliegue (Día 0)
*   **08:00:** Deploy de la Base de Datos y Backend (Ingestor y API).
*   **09:00:** Deploy del Frontend a CDN (Vercel/Netlify/S3).
*   **10:00:** Verificación de salud (Health Checks).
*   **11:00:** Notificar a usuarios Beta para acceso anticipado.

### 3. Monitoreo (Día 1-7)
*   Seguimiento de logs de errores en tiempo real.
*   Verificar consumo de datos en el Dashboard para evitar facturación sorpresa.
*   Soporte técnico directo vía chat.

### 4. Rollback Plan
*   **Backend:** Si la API falla, redirigir el tráfico a la versión `stable` previa (v0.9.x).
*   **Database:** En caso de corrupción, restaurar desde el snapshot diario.
*   **Firmware:** No ejecutar actualizaciones OTA durante el día de lanzamiento web.
