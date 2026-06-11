int led = D0;
int ir = D1;

void setup() {
  // put your setup code here, to run once:
pinMode (led,OUTPUT);
pinMode (ir,INPUT);
Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
 int value = digitalRead (ir);
 Serial.println(value);
}
