# 1. Frente Estratégico — iAgua

## Visión

Convertir el manejo del agua en la agricultura en un proceso basado en datos, accesible y remoto, eliminando el desperdicio y optimizando el crecimiento de los cultivos mediante tecnología IoT de bajo costo y alta confiabilidad.

## Alcance

*   **Fase 1 (MVP):** Control manual de válvulas y monitoreo de humedad vía web sobre redes 2G/4G.
*   **Fase 2 (Estabilización):** Automatización local basada en umbrales, gestión de alertas y persistencia de datos históricos.
*   **Fase 3 (Empresarial):** Sistema multi-campo, multi-usuario, analítica avanzada de consumo y predicción climática.

## Roadmap
| Trimestre | Objetivo Principal |
| :--- | :--- |
| **Q1** | Estabilización de firmware (SIM7600) y Dashboard Mobile-first. |
| **Q2** | Backend server + DB. Persistencia de datos históricos. |
| **Q3** | App móvil nativa (PWA) y sistema de notificaciones Push. |
| **Q4** | Integración con sensores de flujo para medición de volumen real (Litros). |

## KPIs (Criterios de Éxito)
*   **Uptime del Nodo:** >98% (Conexión constante a pesar de condiciones de red).
*   **Latencia de Comando:** <5 segundos desde clic en el web hasta apertura de válvula.
*   **Ahorro de Agua:** Objetivo de reducción del 20% vs riego por tiempo fijo.
*   **Consumo de Datos:** Mantener el uso de SIM <100MB por nodo al mes.

## Reglas de Negocio
1.  **Seguridad:** Una válvula no puede estar abierta más de 60 minutos seguidos (auto-cierre de seguridad).
2.  **Riesgo Climático:** Si se detecta lluvia (vía integración API), se suspenden los riegos programados.
3.  **Prioridad de Comando:** El comando manual del usuario siempre sobreescribe la programación automática.
