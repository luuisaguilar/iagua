# QA Checklist - iAgua

## ⚙️ Hardware (Firmware)
- [ ] El ESP32 se reconecta automáticamente al broker MQTT tras un corte de señal 4G.
- [ ] La lectura analógica del sensor es estable y no fluctúa más de +/- 2% en reposo.
- [ ] La válvula se cierra automáticamente si el comando "abrir" no se confirma después de 1 hora.
- [ ] El LED de estado indica correctamente la conexión (Fijo = Conectado, Parpadeo = Buscando red).

## 🌐 Frontend (Dashboard)
- [ ] La UI se adapta correctamente a pantallas de iPhone y Android (Viewport test).
- [ ] Los gráficos de Chart.js cargan datos en <2 segundos.
- [ ] Se muestra un banner claro cuando no hay conexión con el servidor MQTT.
- [ ] El botón de riego cambia de color inmediatamente al pulsarlo (Optimistic UI).

## 📧 Seguridad & Datos
- [ ] El token JWT expira después de 24 horas.
- [ ] No se envían credenciales MQTT en texto plano por la API.
- [ ] Los datos de humedad se guardan en el DB con el timestamp UTC correcto.
- [ ] El consumo de datos de la SIM no excede los 5 KB por sensor cada 5 minutos.
