# Backlog Priorizado - iAgua

## Prioridad Alta (P0) - Crítico para lanzamiento
1.  **Refactor Firmware (config.h):** Quitar credenciales harcodeadas para permitir escala.
2.  **Seguridad TLS:** Asegurar comunicación MQTT con certificados certificados.
3.  **Persistencia Base:** Ingestor de datos para que los gráficos tengan memoria.
4.  **Autenticación Dashboard:** Login para evitar acceso público no autorizado.

## Prioridad Media (P1) - Valor operativo
5.  **Historial Real:** Interfaz para consultar días previos desde la DB.
6.  **Gestor de Alertas:** Notificaciones en el dashboard por humedad baja (<20%).
7.  **Monitor de Saldo SIM:** Sistema para alertar cuando el plan de datos esté al <20%.
8.  **Watchdog de Red:** Reinicio automático del módem si pierde el GPRS por más de 5 min.

## Prioridad Baja (P2) - Optimización
9.  **Gráficos Avanzados:** Comparativas de humedad entre semanas.
10. **Logs de Sistema:** Diagnóstico remoto de errores del ESP32.
11. **Modo Dark/Light:** Mejora estética del Dashboard.

## Backlog Futurible (P3)
12. **Sensores LoraWAN:** Extender cobertura en campos grandes.
13. **Predicción de Cosecha:** Basada en patrones de humedad históricos.
