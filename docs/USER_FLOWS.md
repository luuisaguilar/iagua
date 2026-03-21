# User Flows Core - iAgua

## Flujo 1: Riego Manual
1.  **Inicio:** El usuario pulsa el ícono de "Gota" o entra al detalle de la zona.
2.  **Acción:** Clic en "Encender riego".
3.  **Procesamiento:**
    *   Dashboard envía mensaje MQTT al tópico `.../valvula/cmd` con payload `{"accion": "abrir"}`.
    *   ESP32 recibe el mensaje y activa el relay físico.
    *   ESP32 responde en el tópico `.../estado` con `{"valvula": "abierta"}`.
4.  **Confirmación:** La UI cambia el estado a "Regando" con una animación de gota.

## Flujo 2: Ajuste de Umbral Automático
1.  **Inicio:** El usuario nota que la tierra está demasiado seca en la "Zona Norte".
2.  **Acción:** Mueve el slider de umbral de 30% a 40%.
3.  **Persistencia:** Dashboard guarda el nuevo valor en la base de datos (vía API).
4.  **Monitoreo:** Cada vez que el sensor reporta una lectura (ej: 38%):
    *   El backend compara 38% con el nuevo umbral 40%.
    *   Como 38 < 40, el backend envía la orden de apertura automática de válvula.

## Flujo 3: Alerta por Sistema Offline
1.  **Detección:** El broker MQTT detecta pérdida de conexión y dispara la "Última voluntad" (LWT).
2.  **Notificación:** El dashboard recibe la señal de `online: false`.
3.  **UX:** La tarjeta de la zona se vuelve gris y se muestra un banner: "Zona X fuera de línea desde hace 5 min".
