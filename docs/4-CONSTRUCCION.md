# 4. Frente de Construcción — iAgua

## Desarrollo Frontend
1.  **Migración a Vite:** Estructura modular de componentes (Atomic Design).
2.  **Context/Redux:** Manejo de estado global para datos en tiempo real de MQTT.
3.  **Visualización:** Gráficos responsivos escalables para dispositivos móviles.

## Desarrollo Backend & API
1.  **Endpoint CRUD:** Gestión de campos y nodos.
2.  **Histórico API:** Proporcionar datos de sensores filtrados por rango de fechas.
3.  **Command Proxy:** Interfaz segura para enviar comandos MQTT desde la web (Webhooks).

## Base de Datos
1.  **Scripts de Migración:** SQL para esquemas iniciales.
2.  **Jobs:** Tareas programadas (cron) para limpiar datos antiguos o generar reportes de consumo mensual automatizados.

## Entregables Técnicos
*   **Firmware:** Repositorio git con versiones etiquetadas por módulo (SIM800 vs SIM7600).
*   **API Docs:** Swagger/OpenAPI para la comunicación Frontend-Backend.
*   **Environment Setup:** Docker Compose para desarrollo local rápido (Postgres + Mosquitto + API).

## Estándares de Código
*   **ESLint/Prettier:** Para JS/TS.
*   **Conventional Commits:** Para claridad en el historial de git.
*   **Arduino Lint:** Para mantener la calidad de los firmwares.
