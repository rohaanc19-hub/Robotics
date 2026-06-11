#include <ESP8266WiFi.h>
#include <WiFiManager.h>
#include <ESP8266HTTPClient.h>
#include <DHT.h>

#define IR_PIN D5
#define LED_PIN D0
#define DHT_PIN D1
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {

  Serial.begin(115200);

  pinMode(IR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  dht.begin();

  WiFiManager wm;

  bool result = wm.autoConnect("ESP8266-Setup");

  if(!result) {
    Serial.println("Failed to connect");
    ESP.restart();
  }

  Serial.println("Connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {

  int irValue = digitalRead(IR_PIN);

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    delay(2000);
    return;
  }

  if (WiFi.status() == WL_CONNECTED) {

    WiFiClient wifiClient;
    HTTPClient http;

    String url =
      "http://10.104.51.89:3000/sendMessage?"
      "name=Hot-Dogs"
      "&msg=" + String(irValue)
      + "&temp=" + String(temperature,1)
      + "&humidity=" + String(humidity,1);

    http.begin(wifiClient, url);

    int responseCode = http.GET();

    if(responseCode > 0) {

      String payload = http.getString();

      if(payload == "0")
        digitalWrite(LED_PIN, HIGH);

      if(payload == "1")
        digitalWrite(LED_PIN, LOW);
    }

    http.end();
  }

  delay(5000);
}


