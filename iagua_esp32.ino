// ============================================================
//  iAgua — ESP32 + SIM800L
//  Sensor humedad + válvula solenoide via MQTT sobre 2G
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
//  ESP32           SIM800L
//  ─────────────────────────
//  GPIO 17 (TX2) → RX
//  GPIO 16 (RX2) → TX
//  GND           → GND
//  ⚠ Alimentar SIM800L con fuente 4.2V 2A SEPARADA (no del ESP32)
//  ⚠ Conectar GND de ambas fuentes juntos
//
//  ESP32           Relay 5V
//  ─────────────────────────
//  GPIO 26       → IN
//  5V            → VCC
//  GND           → GND
//
//  Relay           Válvula solenoide 12V
//  ─────────────────────────────────────
//  COM → Fuente 12V (+)
//  NO  → Cable válvula (+)
//  Otro cable válvula → GND fuente 12V
//
//  ESP32           Sensor capacitivo
//  ─────────────────────────────────
//  GPIO 34 (ADC) → AOUT
//  3.3V          → VCC
//  GND           → GND
//
// ============================================================

// --- Definir ANTES de incluir TinyGSM ---
#define TINY_GSM_MODEM_SIM800
#define TINY_GSM_RX_BUFFER 512

#include <TinyGsmClient.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// ============================================================
//  CONFIGURACIÓN — EDITA ESTOS VALORES
// ============================================================

// APN de tu operadora
const char APN[]      = "internet.itelcel.com"; // Telcel
const char APN_USER[] = "webgprs";
const char APN_PASS[] = "webgprs2002";

// Broker MQTT (HiveMQ Cloud)
// Lo encuentras en: HiveMQ Cloud → tu cluster → Connection Settings
const char BROKER[]   = "xxxxxxxxxxxx.s1.eu.hivemq.cloud"; // <-- cambia esto
const int  BROKER_PORT = 8883; // TLS
const char MQTT_USER[] = "tu_usuario";   // <-- cambia esto
const char MQTT_PASS[] = "tu_password";  // <-- cambia esto

// ID único de este dispositivo / zona
const char DEVICE_ID[] = "z1"; // z1, z2, z3...
const char FARM_ID[]   = "campo";

// Pines
#define PIN_RELAY   26   // Relay → válvula
#define PIN_SENSOR  34   // Sensor capacitivo (ADC)
#define PIN_LED     2    // LED integrado ESP32

// Calibración sensor capacitivo
// Mide estos valores con tu sensor específico:
//   SENSOR_MIN: lectura en aire seco (suelo muy seco)
//   SENSOR_MAX: lectura con sensor sumergido en agua
#define SENSOR_MIN  2800
#define SENSOR_MAX  1200

// Intervalo de publicación de sensor (ms)
#define INTERVALO_SENSOR  300000 // 5 minutos
#define INTERVALO_HBEAT    60000 // 1 minuto (heartbeat)

// ============================================================
//  TÓPICOS MQTT
// ============================================================

// Construidos dinámicamente con FARM_ID y DEVICE_ID:
// Publica: campo/z1/humedad
// Publica: campo/z1/estado
// Publica: campo/gateway/conexion
// Escucha: campo/z1/valvula/cmd

char TOPIC_HUMEDAD[60];
char TOPIC_ESTADO[60];
char TOPIC_CONEXION[60];
char TOPIC_CMD[60];
char CLIENT_ID[40];

// ============================================================
//  VARIABLES GLOBALES
// ============================================================

HardwareSerial SerialGSM(1); // UART1 del ESP32
TinyGsm        modem(SerialGSM);
TinyGsmClient  gsmClient(modem);
PubSubClient   mqtt(gsmClient);

bool   valvulaAbierta = false;
int    humedadActual  = 0;
long   ultimoSensor   = 0;
long   ultimoHbeat    = 0;
int    reconectIntent = 0;

// ============================================================
//  SETUP
// ============================================================

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n========== iAgua ESP32 ==========");

  // Pines
  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_RELAY, LOW); // Válvula cerrada al inicio
  pinMode(PIN_LED, OUTPUT);

  // Construir tópicos
  snprintf(TOPIC_HUMEDAD,  sizeof(TOPIC_HUMEDAD),  "%s/%s/humedad",    FARM_ID, DEVICE_ID);
  snprintf(TOPIC_ESTADO,   sizeof(TOPIC_ESTADO),   "%s/%s/estado",     FARM_ID, DEVICE_ID);
  snprintf(TOPIC_CONEXION, sizeof(TOPIC_CONEXION), "%s/gateway/conexion", FARM_ID);
  snprintf(TOPIC_CMD,      sizeof(TOPIC_CMD),      "%s/%s/valvula/cmd", FARM_ID, DEVICE_ID);
  snprintf(CLIENT_ID,      sizeof(CLIENT_ID),      "iagua_%s_%lu",     DEVICE_ID, millis());

  Serial.printf("Tópico sensor  : %s\n", TOPIC_HUMEDAD);
  Serial.printf("Tópico comando : %s\n", TOPIC_CMD);

  // Iniciar SIM800L
  SerialGSM.begin(9600, SERIAL_8N1, 16, 17); // RX=16, TX=17
  delay(1000);

  iniciarModem();
  conectarMQTT();

  // Primera lectura inmediata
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
    conectarMQTT();
  }
  mqtt.loop();

  long ahora = millis();

  // Leer sensor cada INTERVALO_SENSOR ms
  if (ahora - ultimoSensor >= INTERVALO_SENSOR) {
    leerYPublicarSensor();
    ultimoSensor = ahora;
  }

  // Heartbeat cada minuto
  if (ahora - ultimoHbeat >= INTERVALO_HBEAT) {
    publicarHeartbeat();
    ultimoHbeat = ahora;
  }
}

// ============================================================
//  INICIAR MODEM SIM800L
// ============================================================

void iniciarModem() {
  Serial.println("Iniciando SIM800L...");

  modem.restart();
  delay(3000);

  String info = modem.getModemInfo();
  Serial.printf("Modem: %s\n", info.c_str());

  // Esperar red
  Serial.print("Esperando red...");
  int intentos = 0;
  while (!modem.waitForNetwork(10000L) && intentos < 10) {
    Serial.print(".");
    intentos++;
  }

  if (!modem.isNetworkConnected()) {
    Serial.println("\n❌ Sin señal de red. Verifica la SIM y la antena.");
    parpadearLED(10, 100);
    ESP.restart();
  }
  Serial.printf("\n✓ Red OK — Señal: %d dBm\n", modem.getSignalQuality());

  // Conectar GPRS
  Serial.printf("Conectando a APN: %s\n", APN);
  if (!modem.gprsConnect(APN, APN_USER, APN_PASS)) {
    Serial.println("❌ Error GPRS. Verifica APN.");
    parpadearLED(10, 100);
    ESP.restart();
  }
  Serial.printf("✓ GPRS OK — IP: %s\n", modem.localIP().toString().c_str());
}

// ============================================================
//  CONECTAR AL BROKER MQTT
// ============================================================

void conectarMQTT() {
  mqtt.setServer(BROKER, BROKER_PORT);
  mqtt.setCallback(recibirComando);
  mqtt.setKeepAlive(60);
  mqtt.setBufferSize(512);

  // Mensaje de última voluntad (LWT) — avisa si el dispositivo se cae
  char lwtPayload[80];
  snprintf(lwtPayload, sizeof(lwtPayload),
    "{\"online\":false,\"device\":\"%s\"}", DEVICE_ID);

  Serial.printf("Conectando a broker %s...\n", BROKER);

  int intentos = 0;
  while (!mqtt.connected() && intentos < 5) {
    bool ok = mqtt.connect(
      CLIENT_ID,
      MQTT_USER, MQTT_PASS,
      TOPIC_CONEXION, 1, true, lwtPayload
    );

    if (ok) {
      Serial.println("✓ MQTT conectado");
      mqtt.subscribe(TOPIC_CMD);
      Serial.printf("✓ Suscrito a %s\n", TOPIC_CMD);
      publicarHeartbeat();
      reconectIntent = 0;
      digitalWrite(PIN_LED, HIGH);
    } else {
      Serial.printf("Intento %d fallido (error %d), reintentando...\n",
        intentos + 1, mqtt.state());
      delay(3000 * (intentos + 1));
      intentos++;

      // Si hay problema de red, reiniciar modem
      if (!modem.isGprsConnected()) {
        Serial.println("GPRS caído, reiniciando modem...");
        iniciarModem();
      }
    }
  }

  if (!mqtt.connected()) {
    Serial.println("❌ No se pudo conectar al broker. Reiniciando ESP32...");
    delay(5000);
    ESP.restart();
  }
}

// ============================================================
//  RECIBIR COMANDO DE LA APP (callback MQTT)
// ============================================================

void recibirComando(char* topic, byte* payload, unsigned int length) {
  // Convertir payload a string
  char mensaje[200];
  length = min(length, (unsigned int)(sizeof(mensaje) - 1));
  memcpy(mensaje, payload, length);
  mensaje[length] = '\0';

  Serial.printf("\n📩 Mensaje recibido en %s:\n   %s\n", topic, mensaje);

  // Parsear JSON
  StaticJsonDocument<200> doc;
  DeserializationError err = deserializeJson(doc, mensaje);

  if (err) {
    Serial.printf("❌ Error JSON: %s\n", err.c_str());
    return;
  }

  // Comando de válvula
  if (strcmp(topic, TOPIC_CMD) == 0) {
    const char* accion = doc["accion"];

    if (accion && strcmp(accion, "abrir") == 0) {
      abrirValvula();
    } else if (accion && strcmp(accion, "cerrar") == 0) {
      cerrarValvula();
    } else {
      Serial.printf("⚠ Acción desconocida: %s\n", accion ? accion : "null");
    }
  }
}

// ============================================================
//  CONTROL DE VÁLVULA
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
//  LEER SENSOR DE HUMEDAD
// ============================================================

int leerHumedad() {
  // Promedio de 10 lecturas para estabilidad
  long suma = 0;
  for (int i = 0; i < 10; i++) {
    suma += analogRead(PIN_SENSOR);
    delay(20);
  }
  int raw = suma / 10;

  // Mapear a porcentaje (invertido: más agua = lectura más baja)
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

  // JSON payload
  StaticJsonDocument<100> doc;
  doc["valor"]  = humedadActual;
  doc["unidad"] = "%";
  doc["device"] = DEVICE_ID;

  char payload[100];
  serializeJson(doc, payload);

  bool ok = mqtt.publish(TOPIC_HUMEDAD, payload, true); // retain=true
  Serial.printf("📤 Publicado en %s: %s [%s]\n",
    TOPIC_HUMEDAD, payload, ok ? "OK" : "FAIL");

  if (!ok) parpadearLED(5, 80);
}

// ============================================================
//  PUBLICAR ESTADO DE VÁLVULA
// ============================================================

void publicarEstado() {
  StaticJsonDocument<100> doc;
  doc["valvula"] = valvulaAbierta ? "abierta" : "cerrada";
  doc["device"]  = DEVICE_ID;

  char payload[100];
  serializeJson(doc, payload);

  mqtt.publish(TOPIC_ESTADO, payload, true);
  Serial.printf("📤 Estado válvula: %s\n", payload);
}

// ============================================================
//  HEARTBEAT / CONEXION
// ============================================================

void publicarHeartbeat() {
  // Hora aproximada por millis (sin RTC)
  unsigned long seg = millis() / 1000;
  unsigned int  h   = (seg / 3600) % 24;
  unsigned int  m   = (seg / 60) % 60;

  char timeStr[10];
  snprintf(timeStr, sizeof(timeStr), "%02d:%02d", h, m);

  StaticJsonDocument<150> doc;
  doc["online"]      = true;
  doc["device"]      = DEVICE_ID;
  doc["ultima_sync"] = timeStr;
  doc["rssi"]        = modem.getSignalQuality();
  doc["valvula"]     = valvulaAbierta ? "abierta" : "cerrada";

  char payload[150];
  serializeJson(doc, payload);

  mqtt.publish(TOPIC_CONEXION, payload, true);
  Serial.printf("💓 Heartbeat: %s\n", payload);
}

// ============================================================
//  UTILIDAD — PARPADEAR LED
// ============================================================

void parpadearLED(int veces, int ms) {
  for (int i = 0; i < veces; i++) {
    digitalWrite(PIN_LED, HIGH);
    delay(ms);
    digitalWrite(PIN_LED, LOW);
    delay(ms);
  }
}
