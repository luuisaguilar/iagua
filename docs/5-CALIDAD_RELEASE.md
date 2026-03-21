# 5. Frente de Calidad y Release — iAgua

## Aseguramiento de Calidad (QA)
1.  **Unit Testing (Firmware):** Pruebas de lógica de parseo JSON y estados de válvula (Mocks de MQTT).
2.  **Integration Testing:** Verificar flujo completo `Dashboard -> MQTT -> ESP32 -> Relay`.
3.  **End-to-End (E2E):** Pruebas automatizadas en el dashboard con Playwright/Cypress.
4.  **Stress Testing:** Simular 100 nodos enviando mensajes simultáneamente al broker.

## Checklist de Salida a Producción
- [ ] TLS habilitado en todos los nodos.
- [ ] Credenciales por defecto cambiadas.
- [ ] Límite de consumo de SIM configurado y probado.
- [ ] Logs de errores activos (Sentry/Logflare).
- [ ] Batería/Alimentación verificada para operación 24/7.

## Plan de Lanzamiento (Release)
1.  **Alpha (Laboratorio):** Pruebas con un solo nodo en entorno controlado.
2.  **Beta (Campo Controlado):** Instalación en 1-2 campos reales con supervisión física.
3.  **Stable:** Despliegue masivo y monitoreo vía Dashboard.

## Estrategia de Rollback
*   **Firmware:** Mantener siempre dos particiones en el ESP32 (OTA) para poder revertir a la versión anterior si la nueva falla en conectarse.
*   **Web/Backend:** Uso de despliegues Blue-Green o Canary para revertir cambios en segundos si se detectan errores 500.

## Notas de Versión (Release Notes)
*   **v1.0.0:** Soporte inicial para riego manual, monitoreo de humedad y conectividad 4G.
