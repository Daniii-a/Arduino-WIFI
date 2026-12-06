#include <SoftwareSerial.h>

const uint8_t PIN_ESP_RX = 2;
const uint8_t PIN_ESP_TX = 3;

SoftwareSerial espSerial(PIN_ESP_RX, PIN_ESP_TX);

const unsigned long INTERVALO_ESTADO_MS = 10000;
unsigned long ultimoChequeoMs = 0;

String bufferComando = "";
bool conexionWiFiActiva = false;
String ipAsignada = "0.0.0.0";

void mostrarMenu() {
  Serial.println("============================================================");
  Serial.println("Simulacion Arduino UNO + ESP8266 (ESP-01S) - Pines 2 y 3");
  Serial.println("Comandos disponibles en Monitor Serie:");
  Serial.println("  AT      -> Verificar enlace con el modulo ESP8266");
  Serial.println("  WIFI    -> Simular conexion Wi-Fi y asignacion de IP");
  Serial.println("  SEND    -> Simular envio de datos por via IP");
  Serial.println("  STATUS  -> Mostrar estado actual del enlace y la IP");
  Serial.println("============================================================");
}

void ejecutarComando(String cmd) {
  cmd.trim();
  cmd.toUpperCase();

  if (cmd.length() == 0) {
    return;
  }

  Serial.print("> ");
  Serial.println(cmd);

  espSerial.println(cmd);

  if (cmd == "AT") {
    Serial.println("[Serial -> ESP8266 pines 2/3] Comando AT transmitido.");
    Serial.println("[Simulacion ESP8266] OK - Modulo ESP8266 listo a 9600 baudios.");
  } else if (cmd == "WIFI") {
    conexionWiFiActiva = true;
    ipAsignada = "192.168.1.104";
    Serial.println("[Serial -> ESP8266 pines 2/3] Configurando red Wi-Fi...");
    Serial.println("[Simulacion ESP8266] WIFI CONNECTED");
    Serial.print("[Simulacion ESP8266] WIFI GOT IP: ");
    Serial.println(ipAsignada);
  } else if (cmd == "SEND") {
    if (!conexionWiFiActiva) {
      Serial.println("[Aviso] No hay conexion Wi-Fi activa. Ejecute WIFI primero.");
    } else {
      Serial.print("[Serial -> ESP8266 pines 2/3] Enviando paquete TCP/IP hacia ");
      Serial.print(ipAsignada);
      Serial.println("...");
      Serial.println("[Simulacion ESP8266] AT+CIPSTART=\"TCP\",\"192.168.1.50\",80 -> OK");
      Serial.println("[Simulacion ESP8266] Payload enviado: {\"nodo\":\"arduino-uno\",\"estado\":\"ok\"}");
      Serial.println("[Simulacion ESP8266] SEND OK");
    }
  } else if (cmd == "STATUS") {
    Serial.print("[Estado] Wi-Fi: ");
    Serial.print(conexionWiFiActiva ? "CONECTADO" : "DESCONECTADO");
    Serial.print(" | IP local: ");
    Serial.println(ipAsignada);
  } else {
    Serial.print("[Serial -> ESP8266 pines 2/3] Trama enviada: ");
    Serial.println(cmd);
  }
}

void setup() {
  Serial.begin(9600);
  espSerial.begin(9600);
  ultimoChequeoMs = millis();

  mostrarMenu();
}

void loop() {
  unsigned long ahoraMs = millis();

  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n') {
      ejecutarComando(bufferComando);
      bufferComando = "";
    } else if (c != '\r') {
      bufferComando += c;
    }
  }

  while (espSerial.available() > 0) {
    char resp = espSerial.read();
    Serial.write(resp);
  }

  if (ahoraMs - ultimoChequeoMs >= INTERVALO_ESTADO_MS) {
    ultimoChequeoMs = ahoraMs;
  }
}
