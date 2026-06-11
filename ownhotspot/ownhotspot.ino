#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>        // changed from Servo.h

ESP8266WebServer server(80);
Servo myServo;

#define SERVO_PIN D4
#define LED_PIN D0

String webpage = R"====(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP8266 Control</title>
<style>
body{
  text-align:center;
  font-family:Arial;
  margin-top:40px;
}
button{
  width:120px;
  height:50px;
  font-size:18px;
  margin:5px;
}
.slider{
  width:80%;
}
</style>
</head>
<body>
<h2>ESP8266 Control Panel</h2>
<button onclick="fetch('/led?state=on')">LED ON</button>
<button onclick="fetch('/led?state=off')">LED OFF</button>
<br><br>
<input type="range"
       min="0"
       max="180"
       value="90"
       class="slider"
       oninput="moveServo(this.value)">
<p>Angle : <span id="angle">90</span>°</p>
<script>
function moveServo(val){
  document.getElementById("angle").innerHTML = val;
  fetch('/servo?angle=' + val);
}
</script>
</body>
</html>
)====";

void handleRoot() {
  server.send(200, "text/html", webpage);
}

void handleLED() {
  String state = server.arg("state");
  if(state == "on") {
    digitalWrite(LED_PIN, HIGH);
  }
  else if(state == "off") {
    digitalWrite(LED_PIN, LOW);
  }
  server.send(200, "text/plain", "OK");
}

void handleServo() {
  int angle = server.arg("angle").toInt();
  angle = constrain(angle, 0, 180);
  myServo.write(angle);
  Serial.print("Servo Angle: ");
  Serial.println(angle);
  server.send(200, "text/plain", String(angle));
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  myServo.attach(SERVO_PIN);
  myServo.write(90);

  // ---- ACCESS POINT MODE ----
  WiFi.mode(WIFI_AP);
  WiFi.softAP("ESP8266_AP", "12345678");
  Serial.println("");
  Serial.println("Access Point Started!");
  Serial.print("Connect to WiFi: ESP8266_AP   Password: 12345678");
  Serial.println("");
  Serial.print("Open in browser: ");
  Serial.println(WiFi.softAPIP()); // will print 192.168.4.1
  // ---------------------------

  server.on("/", handleRoot);
  server.on("/led", handleLED);
  server.on("/servo", handleServo);
  server.begin();
  Serial.println("Server Started");
}

void loop() {
  server.handleClient();
}