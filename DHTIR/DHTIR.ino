#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <DHT.h>

// WiFi Credentials
const char* ssid = "II_CLUB";
const char* password = "123456789";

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

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("Connected to WiFi");
}

void loop() {

  int irValue = digitalRead(IR_PIN);

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read DHT11");
    delay(2000);
    return;
  }

  Serial.print("Temperature: ");
  Serial.println(temperature);

  Serial.print("Humidity: ");
  Serial.println(humidity);

  if (WiFi.status() == WL_CONNECTED) {

    WiFiClient wifiClient;
    HTTPClient http;

    String url =
      "http://10.104.51.89:3000/sendMessage?"
      "name=Hot-Dogs"
      "&msg=" + String(irValue) +
      "&temp=" + String(temperature, 1) +
      "&humidity=" + String(humidity, 1);

    Serial.println(url);

    http.begin(wifiClient, url);

    int httpResponseCode = http.GET();

    if (httpResponseCode > 0) {

      Serial.print("HTTP Response Code: ");
      Serial.println(httpResponseCode);

      String payload = http.getString();

      Serial.print("Response: ");
      Serial.println(payload);

      if (payload == "0") {
        digitalWrite(LED_PIN, HIGH);
      }

      if (payload == "1") {
        digitalWrite(LED_PIN, LOW);
      }

    } else {

      Serial.print("Error Code: ");
      Serial.println(httpResponseCode);

      Serial.println(http.errorToString(httpResponseCode));
    }

    http.end();
  }

  delay(5000);
}

