# Matriz de Permisos — iAgua

## Roles Definidos
1.  **SuperAdmin:** Control total sobre todos los campos, usuarios y configuraciones globales.
2.  **Owner (Dueño de Campo):** Control total sobre sus campos asignados y gestión de operadores locales.
3.  **Operator (Operador):** Capacidad de ver estado y operar válvulas manualmente, sin acceso a configuraciones críticas.
4.  **Observer (Observador):** Solo lectura de humedad e historial, sin permisos de actuación.

## Tabla de Permisos (RBAC)
| Recurso | Acción | SuperAdmin | Owner | Operator | Observer |
| :--- | :--- | :---: | :---: | :---: | :---: |
| **Devices** | Crear / Eliminar | ✅ | ✅ | ❌ | ❌ |
| **Devices** | Editar Nombre | ✅ | ✅ | ✅ | ❌ |
| **Válvulas** | Abrir / Cerrar | ✅ | ✅ | ✅ | ❌ |
| **Umbrales** | Cambiar (%) | ✅ | ✅ | ✅ | ❌ |
| **Historial** | Ver Logs | ✅ | ✅ | ✅ | ✅ |
| **Usuarios** | Gestionar | ✅ | ✅* | ❌ | ❌ |
| **MQTT** | Ver Secretos | ✅ | ❌** | ❌ | ❌ |

*\*Solo puede gestionar operadores de su propio campo.
\*\*Los secretos MQTT se inyectan encriptados por el SuperAdmin.*
