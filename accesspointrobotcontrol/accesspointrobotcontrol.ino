#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>

ESP8266WebServer server(80);
Servo servoMotor;

// Motor Pins
#define M11 D0
#define M12 D1
#define M21 D2
#define M22 D3

// Enable Pins
#define EN1 D5
#define EN2 D6

// Servo Pin
#define SERVO_PIN D4

int motorSpeed = 200;

String webpage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Robot Controller</title>

<style>
*{
  margin:0;
  padding:0;
  box-sizing:border-box;
  -webkit-user-select:none;
  user-select:none;
}

body{
  font-family:Arial;
  background:#111827;
  color:white;
  text-align:center;
  padding:20px;
}

h1{
  margin-bottom:20px;
}

.container{
  max-width:400px;
  margin:auto;
}

button{
  width:100px;
  height:60px;
  font-size:20px;
  border:none;
  border-radius:12px;
  background:#2563eb;
  color:white;
  margin:8px;
  cursor:pointer;
}

button:active{
  background:#1d4ed8;
}

.slider{
  width:90%;
  margin-top:10px;
}

.card{
  background:#1f2937;
  padding:20px;
  border-radius:15px;
  margin-bottom:20px;
}

.value{
  font-size:20px;
  margin-top:10px;
}
</style>
</head>

<body>

<div class="container">

<h1>🤖 Robot Controller</h1>

<div class="card">

<button onclick="move('forward')">⬆</button>

<br>

<button onclick="move('left')">⬅</button>
<button onclick="move('stop')">⏹</button>
<button onclick="move('right')">➡</button>

<br>

<button onclick="move('backward')">⬇</button>

</div>

<div class="card">

<h3>Servo Angle</h3>

<input
type="range"
min="0"
max="180"
value="90"
class="slider"
id="servoSlider"
oninput="servo(this.value)"
>

<div class="value">
<span id="servoVal">90</span>°
</div>

</div>

<div class="card">

<h3>Motor Speed</h3>

<input
type="range"
min="100"
max="255"
value="200"
class="slider"
id="speedSlider"
oninput="speed(this.value)"
>

<div class="value">
<span id="speedVal">200</span>
</div>

</div>

</div>

<script>

function move(dir){
  fetch('/move?dir=' + dir);
}

function servo(val){
  document.getElementById('servoVal').innerHTML = val;
  fetch('/servo?angle=' + val);
}

function speed(val){
  document.getElementById('speedVal').innerHTML = val;
  fetch('/speed?value=' + val);
}

</script>

</body>
</html>
)rawliteral";

void stopRobot() {
  digitalWrite(M11, LOW);
  digitalWrite(M12, LOW);
  digitalWrite(M21, LOW);
  digitalWrite(M22, LOW);
}

void forward() {
  digitalWrite(M11, HIGH);
  digitalWrite(M12, LOW);

  digitalWrite(M21, HIGH);
  digitalWrite(M22, LOW);
}

void backward() {
  digitalWrite(M11, LOW);
  digitalWrite(M12, HIGH);

  digitalWrite(M21, LOW);
  digitalWrite(M22, HIGH);
}

void left() {
  digitalWrite(M11, LOW);
  digitalWrite(M12, HIGH);

  digitalWrite(M21, HIGH);
  digitalWrite(M22, LOW);
}

void right() {
  digitalWrite(M11, HIGH);
  digitalWrite(M12, LOW);

  digitalWrite(M21, LOW);
  digitalWrite(M22, HIGH);
}

void handleRoot() {
  server.send(200, "text/html", webpage);
}

void handleMove() {

  String dir = server.arg("dir");

  if(dir == "forward")
    forward();

  else if(dir == "backward")
    backward();

  else if(dir == "left")
    left();

  else if(dir == "right")
    right();

  else
    stopRobot();

  server.send(200, "text/plain", "OK");
}

void handleServo() {

  int angle = server.arg("angle").toInt();

  angle = constrain(angle, 0, 180);

  servoMotor.write(angle);

  server.send(200, "text/plain", "Servo Updated");
}

void handleSpeed() {

  motorSpeed = server.arg("value").toInt();

  motorSpeed = constrain(motorSpeed, 100, 255);

  analogWrite(EN1, motorSpeed);
  analogWrite(EN2, motorSpeed);

  server.send(200, "text/plain", "Speed Updated");
}

void setup() {

  Serial.begin(115200);

  pinMode(M11, OUTPUT);
  pinMode(M12, OUTPUT);
  pinMode(M21, OUTPUT);
  pinMode(M22, OUTPUT);

  pinMode(EN1, OUTPUT);
  pinMode(EN2, OUTPUT);

  stopRobot();

  analogWriteRange(255);

  analogWrite(EN1, motorSpeed);
  analogWrite(EN2, motorSpeed);

  servoMotor.attach(SERVO_PIN);
  servoMotor.write(90);

  WiFi.mode(WIFI_AP);

  WiFi.softAP("gangwarszuper", "Rohuuuuu");

  Serial.println();
  Serial.println("Robot Controller Ready");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/move", handleMove);
  server.on("/servo", handleServo);
  server.on("/speed", handleSpeed);

  server.begin();
}

void loop() {
  server.handleClient();
}
//
