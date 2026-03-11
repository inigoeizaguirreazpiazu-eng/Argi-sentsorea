#include <ESP8266WiFi.h>
#include <PubSubClient.h>

// ===== THINGSBOARD =====
#define TOKEN "XvUZo6Nws5LmGIp1Mdo0"
#define THINGSBOARD_SERVER "eu.thingsboard.cloud"
#define THINGSBOARD_PORT 1883

// ===== WIFI =====
const char* ssid = "OLP";
const char* password = "oteitzaLP";

// ===== PINAK =====
const int ldrPin = A0;
const int ledPin = D5;

// ===== ALDAGAIAK =====
int ldrValue = 0;

int thresholdOn  = 1010;
int thresholdOff = 1010;

bool ledState = false;

// ===== OBJEKTUAK =====
WiFiClient espClient;
PubSubClient client(espClient);

// ===== WIFI KONEXIOA =====
void conectarWiFi() {

  Serial.print("WiFi-ra konektatzen");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println(" Konektatuta!");
  Serial.print("IP helbidea: ");
  Serial.println(WiFi.localIP());
}

// ===== THINGSBOARD KONEXIOA =====
void reconnect() {

  while (!client.connected()) {

    Serial.print("ThingsBoard-era konektatzen...");

    if (client.connect("NodeMCU", TOKEN, NULL)) {
      Serial.println(" Konektatuta!");
    } 
    else {
      Serial.print(" Errorea: ");
      Serial.println(client.state());
      Serial.println(" Berriro saiatzen...");
      delay(2000);
    }
  }
}

void setup() {

  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);

  conectarWiFi();

  client.setServer(THINGSBOARD_SERVER, THINGSBOARD_PORT);
}

void loop() {

  if (!client.connected()) {
    reconnect();
  }

  client.loop();

  // ===== LDR IRAKURKETA =====
  ldrValue = analogRead(ldrPin);

  // LED PIZTU
  if (ldrValue < thresholdOn) {
    ledState = true;
  }

  // LED ITZALI
  if (ldrValue > thresholdOff) {
    ledState = false;
  }

  digitalWrite(ledPin, ledState);

  // ===== JSON SORTU =====
  String payload = "{";
  payload += "\"LDR\":";
  payload += ldrValue;
  payload += ",";
  payload += "\"LED\":";
  payload += ledState;
  payload += "}";

  // ===== THINGSBOARD-ERA BIDALI =====
  client.publish("v1/devices/me/telemetry", payload.c_str());

  // ===== SERIAL MONITORREAN ERAKUTSI =====
  Serial.print("LDR balioa: ");
  Serial.print(ldrValue);
  Serial.print(" | LED egoera: ");
  Serial.println(ledState ? "PIZTUTA" : "ITZALITA");

  delay(200);
}
