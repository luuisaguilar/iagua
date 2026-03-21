# API Spec Básica - iAgua (REST v1)

## Base URL
`https://api.iagua.io/v1`

## Endpoints

### 1. Dispositivos (Devices)
*   **GET `/devices`**: Lista todos los dispositivos del usuario con su último estado.
*   **GET `/devices/{id}`**: Detalle de un dispositivo específico.
*   **PATCH `/devices/{id}`**: Actualiza nombre, umbral o estado activo.
    *   Payload: `{"name": "Zona N.", "moisture_threshold": 35}`

### 2. Mediciones (Moisture)
*   **GET `/devices/{id}/moisture`**: Obtiene historial de humedad.
    *   Params: `?start=1710920000&end=1711006400&res=1h`

### 3. Comandos (Commands)
*   **POST `/devices/{id}/command`**: Envía comando a la válvula (Proxy a MQTT).
    *   Payload: `{"action": "open" | "close"}`
    *   Auth: Requiere JWT con rol `Operator` o superior.

### 4. Sesión (Auth)
*   **POST `/auth/login`**: Intercambia credenciales por un JWT token.
*   **GET `/auth/me`**: Información del perfil de usuario y sus granjas asociadas.
