int led = D3;

void setup() {
  // put your setup code here, to run once:
pinMode(led, OUTPUT);
//for (int i=0; i<=10;i++){
 //digitalWrite (led, HIGH);
 //delay (100);
 //digitalWrite (led, LOW);
 //delay (100);
 // }
}

void loop() {
  // put your main code here, to run repeatedly:
  for (int i=0;i<=1000;i++)
  {analogWrite (led, i);
 delay (1000);}
//analogWrite (led, 255);
 //delay (1000);
 //analogWrite (led, 100);
 //delay (1000);
 //analogWrite (led, 1000);
 //delay (1000);}//
}
