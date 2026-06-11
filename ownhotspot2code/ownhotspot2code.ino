#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>

ESP8266WebServer server(80);

Servo myServo;

#define SERVO_PIN D4
#define LED_PIN D0

String webpage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP8266 Servo Control</title>
<style>
body{
    font-family:Arial;
    text-align:center;
    margin-top:40px;
}
button{
    width:120px;
    height:50px;
    font-size:18px;
    margin:10px;
}
.slider{
    width:80%;
}
</style>
</head>
<body>

<h2>ESP8266 Servo Control</h2>

<button onclick="ledOn()">LED ON</button>
<button onclick="ledOff()">LED OFF</button>

<br><br>

<h3>Servo Position</h3>

<input type="range" min="0" max="180" value="90"
class="slider" id="servoSlider"
oninput="moveServo(this.value)">

<p>Angle: <span id="angle">90</span>°</p>

<script>

function ledOn(){
  fetch('/led?state=on');
}

function ledOff(){
  fetch('/led?state=off');
}

function moveServo(val){
  document.getElementById("angle").innerHTML = val;
  fetch('/servo?angle=' + val);
}

</script>

</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", webpage);
}

void handleLED() {

  String state = server.arg("state");

  if(state == "on") {
    digitalWrite(LED_PIN, HIGH);
    server.send(200, "text/plain", "LED ON");
  }
  else if(state == "off") {
    digitalWrite(LED_PIN, LOW);
    server.send(200, "text/plain", "LED OFF");
  }
  else {
    server.send(400, "text/plain", "Invalid State");
  }
}

void handleServo() {

  int angle = server.arg("angle").toInt();

  angle = constrain(angle, 0, 180);

  myServo.write(angle);

  server.send(200, "text/plain",
              "Servo moved to " + String(angle));
}

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  myServo.attach(SERVO_PIN);
  myServo.write(90);

  WiFi.softAP("Team1", "12345678");

  Serial.println();
  Serial.println("AP Started");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);

  server.on("/led", HTTP_GET, handleLED);

  server.on("/servo", HTTP_GET, handleServo);

  server.begin();

  Serial.println("Web Server Started");
}

void loop() {
  server.handleClient();
}


