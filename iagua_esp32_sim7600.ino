// ============================================================
//  iAgua — ESP32 + SIM7600 (4G LTE)
//  Sensor humedad + válvula solenoide via MQTT sobre 4G
// ============================================================
//
//  LIBRERÍAS REQUERIDAS (instalar en Arduino IDE):
//  - TinyGSM          by Volodymyr Shymanskyy  (v0.11.5+)
//  - PubSubClient     by Nick O'Leary          (v2.8+)
//  - ArduinoJson      by Benoit Blanchon       (v6.x)
//
//  Instalar: Arduino IDE → Sketch → Include Library → Manage Libraries
//
// ============================================================
//  CONEXIONES FÍSICAS
// ============================================================
//
//  ESP32            SIM7600
//  ──────────────────────────────
//  GPIO 17 (TX2) → RXD
//  GPIO 16 (RX2) → TXD
//  GPIO 5        → PWRKEY  (encendido del módulo)
//  GND           → GND
//
//  ⚠ Alimentar SIM7600 con 5V 2A MÍNIMO (preferible 3A)
//    Muchos problemas de conexión son por voltaje insuficiente
//  ⚠ Conectar GND de ambas fuentes juntos
//  ⚠ El SIM7600 es 3.3V lógico — compatible directo con ESP32
//
//  ESP32            Relay 5V
//  ──────────────────────────
//  GPIO 26       → IN
//  5V            → VCC
//  GND           → GND
//
//  Relay            Válvula solenoide 12V
//  ────────────────────────────────────────
//  COM  → Fuente 12V (+)
//  NO   → Cable válvula (+)
//  Otro cable válvula → GND fuente 12V
//
//  ESP32            Sensor capacitivo
//  ───────────────────────────────────
//  GPIO 34 (ADC) → AOUT
//  3.3V          → VCC
//  GND           → GND
//
// ============================================================

// --- Definir ANTES de incluir TinyGSM ---
#define TINY_GSM_MODEM_SIM7600       // <-- Cambiado de SIM800 a SIM7600
#define TINY_GSM_RX_BUFFER 1024      // Buffer más grande para 4G

#include <TinyGsmClient.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// ============================================================
//  CONFIGURACIÓN — EDITA ESTOS VALORES
// ============================================================

// APN de tu operadora
const char APN[]      = "internet.itelcel.com"; // Telcel 4G
const char APN_USER[] = "webgprs";
const char APN_PASS[] = "webgprs2002";

// Broker MQTT (HiveMQ Cloud)
// Lo encuentras en: HiveMQ Cloud → tu cluster → Connection Settings
const char BROKER[]    = "xxxxxxxxxxxx.s1.eu.hivemq.cloud"; // <-- cambia esto
const int  BROKER_PORT = 8883; // TLS
const char MQTT_USER[] = "tu_usuario";   // <-- cambia esto
const char MQTT_PASS[] = "tu_password";  // <-- cambia esto

// ID único de este dispositivo / zona
const char DEVICE_ID[] = "z1"; // z1, z2, z3...
const char FARM_ID[]   = "campo";

// Pines
#define PIN_RELAY    26  // Relay → válvula
#define PIN_SENSOR   34  // Sensor capacitivo (ADC)
#define PIN_LED       2  // LED integrado ESP32
#define PIN_PWRKEY    5  // Pin de encendido del SIM7600

// Calibración sensor capacitivo
// Mide estos valores con tu sensor específico:
//   SENSOR_MIN: lectura en aire (suelo muy seco)  → típico ~2800
//   SENSOR_MAX: lectura en agua (suelo saturado)  → típico ~1200
#define SENSOR_MIN  2800
#define SENSOR_MAX  1200

// Intervalos
#define INTERVALO_SENSOR  300000  // 5 minutos
#define INTERVALO_HBEAT    60000  // 1 minuto (heartbeat)

// ============================================================
//  TÓPICOS MQTT
// ============================================================
//
//  Publica : campo/z1/humedad
//  Publica : campo/z1/estado
//  Publica : campo/gateway/conexion
//  Escucha : campo/z1/valvula/cmd

char TOPIC_HUMEDAD[60];
char TOPIC_ESTADO[60];
char TOPIC_CONEXION[60];
char TOPIC_CMD[60];
char CLIENT_ID[40];

// ============================================================
//  VARIABLES GLOBALES
// ============================================================

HardwareSerial SerialGSM(1);
TinyGsm        modem(SerialGSM);
TinyGsmClient  gsmClient(modem);
PubSubClient   mqtt(gsmClient);

bool  valvulaAbierta = false;
int   humedadActual  = 0;
long  ultimoSensor   = 0;
long  ultimoHbeat    = 0;

// ============================================================
//  SETUP
// ============================================================

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n========== iAgua ESP32 + SIM7600 ==========");

  // Pines
  pinMode(PIN_RELAY,  OUTPUT);
  pinMode(PIN_LED,    OUTPUT);
  pinMode(PIN_PWRKEY, OUTPUT);
  digitalWrite(PIN_RELAY, LOW); // Válvula cerrada al inicio

  // Construir tópicos dinámicamente
  snprintf(TOPIC_HUMEDAD,  sizeof(TOPIC_HUMEDAD),  "%s/%s/humedad",      FARM_ID, DEVICE_ID);
  snprintf(TOPIC_ESTADO,   sizeof(TOPIC_ESTADO),   "%s/%s/estado",       FARM_ID, DEVICE_ID);
  snprintf(TOPIC_CONEXION, sizeof(TOPIC_CONEXION), "%s/gateway/conexion", FARM_ID);
  snprintf(TOPIC_CMD,      sizeof(TOPIC_CMD),      "%s/%s/valvula/cmd",  FARM_ID, DEVICE_ID);
  snprintf(CLIENT_ID,      sizeof(CLIENT_ID),      "iagua_%s_%lu",       DEVICE_ID, millis());

  Serial.printf("Tópico sensor  : %s\n", TOPIC_HUMEDAD);
  Serial.printf("Tópico comando : %s\n", TOPIC_CMD);

  // Iniciar serial del SIM7600
  SerialGSM.begin(115200, SERIAL_8N1, 16, 17); // RX=16, TX=17
  delay(500);

  encenderSIM7600();
  iniciarModem();
  conectarMQTT();

  // Primera lectura inmediata al arrancar
  leerYPublicarSensor();
}

// ============================================================
//  LOOP
// ============================================================

void loop() {
  // Mantener conexión MQTT viva
  if (!mqtt.connected()) {
    Serial.println("MQTT desconectado, reconectando...");
    parpadearLED(3, 200);

    // Verificar si el GPRS sigue activo
    if (!modem.isGprsConnected()) {
      Serial.println("GPRS caído, reiniciando modem...");
      iniciarModem();
    }
    conectarMQTT();
  }

  mqtt.loop();

  long ahora = millis();

  // Leer y publicar sensor
  if (ahora - ultimoSensor >= INTERVALO_SENSOR) {
    leerYPublicarSensor();
    ultimoSensor = ahora;
  }

  // Heartbeat
  if (ahora - ultimoHbeat >= INTERVALO_HBEAT) {
    publicarHeartbeat();
    ultimoHbeat = ahora;
  }
}

// ============================================================
//  ENCENDER SIM7600
// ============================================================

void encenderSIM7600() {
  Serial.println("Encendiendo SIM7600...");

  // Pulso en PWRKEY para encender el módulo
  digitalWrite(PIN_PWRKEY, HIGH);
  delay(500);
  digitalWrite(PIN_PWRKEY, LOW);
  delay(3000); // Esperar que el módulo arranque

  Serial.println("✓ Pulso PWRKEY enviado");
}

// ============================================================
//  INICIAR MODEM SIM7600
// ============================================================

void iniciarModem() {
  Serial.println("Inicializando SIM7600...");

  modem.restart();
  delay(5000); // SIM7600 tarda más que SIM800L en arrancar

  String info = modem.getModemInfo();
  Serial.printf("Modem: %s\n", info.c_str());

  // Verificar SIM
  String simStatus = modem.getSimStatus() == SIM_READY ? "OK" : "ERROR";
  Serial.printf("SIM: %s\n", simStatus.c_str());

  if (modem.getSimStatus() != SIM_READY) {
    Serial.println("❌ SIM no detectada. Verifica que esté bien insertada.");
    parpadearLED(10, 100);
    ESP.restart();
  }

  // Esperar red
  Serial.print("Esperando red 4G...");
  int intentos = 0;
  while (!modem.waitForNetwork(15000L) && intentos < 8) {
    Serial.print(".");
    intentos++;
  }

  if (!modem.isNetworkConnected()) {
    Serial.println("\n❌ Sin señal 4G. Verifica antena y cobertura.");
    parpadearLED(10, 100);
    ESP.restart();
  }

  // Calidad de señal (0-31, mayor es mejor)
  int rssi = modem.getSignalQuality();
  Serial.printf("\n✓ Red 4G OK — Señal: %d/31", rssi);
  if      (rssi > 20) Serial.println(" (Excelente)");
  else if (rssi > 10) Serial.println(" (Buena)");
  else                Serial.println(" (Débil — considera mejor antena)");

  // Conectar datos (GPRS/LTE)
  Serial.printf("Conectando a APN: %s\n", APN);
  if (!modem.gprsConnect(APN, APN_USER, APN_PASS)) {
    Serial.println("❌ Error al conectar datos. Verifica APN.");
    parpadearLED(10, 100);
    ESP.restart();
  }

  Serial.printf("✓ 4G OK — IP: %s\n", modem.localIP().toString().c_str());

  // Operadora
  String op = modem.getOperator();
  Serial.printf("✓ Operadora: %s\n", op.c_str());
}

// ============================================================
//  CONECTAR MQTT
// ============================================================

void conectarMQTT() {
  mqtt.setServer(BROKER, BROKER_PORT);
  mqtt.setCallback(recibirComando);
  mqtt.setKeepAlive(60);
  mqtt.setBufferSize(512);

  // Mensaje LWT — avisa al broker si el dispositivo se desconecta
  char lwtPayload[80];
  snprintf(lwtPayload, sizeof(lwtPayload),
    "{\"online\":false,\"device\":\"%s\"}", DEVICE_ID);

  Serial.printf("Conectando a broker %s:%d...\n", BROKER, BROKER_PORT);

  int intentos = 0;
  while (!mqtt.connected() && intentos < 5) {
    bool ok = mqtt.connect(
      CLIENT_ID,
      MQTT_USER, MQTT_PASS,
      TOPIC_CONEXION, 1, true, lwtPayload
    );

    if (ok) {
      Serial.println("✓ MQTT conectado");
      mqtt.subscribe(TOPIC_CMD, 1); // QoS 1 para comandos importantes
      Serial.printf("✓ Suscrito a %s\n", TOPIC_CMD);
      publicarHeartbeat();
      digitalWrite(PIN_LED, HIGH);
    } else {
      Serial.printf("Intento %d fallido (código %d), reintentando en %ds...\n",
        intentos + 1, mqtt.state(), (intentos + 1) * 3);
      delay(3000 * (intentos + 1));
      intentos++;
    }
  }

  if (!mqtt.connected()) {
    Serial.println("❌ No se pudo conectar al broker. Reiniciando...");
    delay(5000);
    ESP.restart();
  }
}

// ============================================================
//  RECIBIR COMANDO DE LA APP (callback MQTT)
// ============================================================

void recibirComando(char* topic, byte* payload, unsigned int length) {
  char mensaje[200];
  length = min(length, (unsigned int)(sizeof(mensaje) - 1));
  memcpy(mensaje, payload, length);
  mensaje[length] = '\0';

  Serial.printf("\n📩 Comando recibido [%s]:\n   %s\n", topic, mensaje);

  StaticJsonDocument<200> doc;
  DeserializationError err = deserializeJson(doc, mensaje);

  if (err) {
    Serial.printf("❌ Error JSON: %s\n", err.c_str());
    return;
  }

  if (strcmp(topic, TOPIC_CMD) == 0) {
    const char* accion = doc["accion"];

    if      (accion && strcmp(accion, "abrir")  == 0) abrirValvula();
    else if (accion && strcmp(accion, "cerrar") == 0) cerrarValvula();
    else Serial.printf("⚠ Acción desconocida: %s\n", accion ? accion : "null");
  }
}

// ============================================================
//  CONTROL VÁLVULA
// ============================================================

void abrirValvula() {
  Serial.println("🟢 Abriendo válvula...");
  digitalWrite(PIN_RELAY, HIGH);
  valvulaAbierta = true;
  publicarEstado();
  parpadearLED(2, 100);
}

void cerrarValvula() {
  Serial.println("🔴 Cerrando válvula...");
  digitalWrite(PIN_RELAY, LOW);
  valvulaAbierta = false;
  publicarEstado();
  parpadearLED(1, 300);
}

// ============================================================
//  LEER SENSOR HUMEDAD
// ============================================================

int leerHumedad() {
  // Promedio de 10 lecturas para eliminar ruido
  long suma = 0;
  for (int i = 0; i < 10; i++) {
    suma += analogRead(PIN_SENSOR);
    delay(20);
  }
  int raw = suma / 10;

  // Mapear a porcentaje
  int pct = map(raw, SENSOR_MIN, SENSOR_MAX, 0, 100);
  pct = constrain(pct, 0, 100);

  Serial.printf("Sensor RAW: %d → Humedad: %d%%\n", raw, pct);
  return pct;
}

// ============================================================
//  PUBLICAR SENSOR
// ============================================================

void leerYPublicarSensor() {
  humedadActual = leerHumedad();

  StaticJsonDocument<120> doc;
  doc["valor"]  = humedadActual;
  doc["unidad"] = "%";
  doc["device"] = DEVICE_ID;

  char payload[120];
  serializeJson(doc, payload);

  bool ok = mqtt.publish(TOPIC_HUMEDAD, payload, true); // retain=true
  Serial.printf("📤 %s → %s [%s]\n", TOPIC_HUMEDAD, payload, ok ? "OK" : "FAIL");

  if (!ok) parpadearLED(5, 80);
}

// ============================================================
//  PUBLICAR ESTADO VÁLVULA
// ============================================================

void publicarEstado() {
  StaticJsonDocument<120> doc;
  doc["valvula"] = valvulaAbierta ? "abierta" : "cerrada";
  doc["device"]  = DEVICE_ID;

  char payload[120];
  serializeJson(doc, payload);

  mqtt.publish(TOPIC_ESTADO, payload, true);
  Serial.printf("📤 %s → %s\n", TOPIC_ESTADO, payload);
}

// ============================================================
//  HEARTBEAT
// ============================================================

void publicarHeartbeat() {
  unsigned long seg = millis() / 1000;
  char timeStr[10];
  snprintf(timeStr, sizeof(timeStr), "%02lu:%02lu",
    (seg / 3600) % 24, (seg / 60) % 60);

  StaticJsonDocument<200> doc;
  doc["online"]      = true;
  doc["device"]      = DEVICE_ID;
  doc["ultima_sync"] = timeStr;
  doc["rssi"]        = modem.getSignalQuality();
  doc["red"]         = "4G";
  doc["valvula"]     = valvulaAbierta ? "abierta" : "cerrada";

  char payload[200];
  serializeJson(doc, payload);

  mqtt.publish(TOPIC_CONEXION, payload, true);
  Serial.printf("💓 Heartbeat: %s\n", payload);
}

// ============================================================
//  UTILIDAD — LED
// ============================================================

void parpadearLED(int veces, int ms) {
  for (int i = 0; i < veces; i++) {
    digitalWrite(PIN_LED, HIGH); delay(ms);
    digitalWrite(PIN_LED, LOW);  delay(ms);
  }
}
