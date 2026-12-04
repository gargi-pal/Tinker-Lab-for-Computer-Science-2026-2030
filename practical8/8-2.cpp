#include <SoftwareSerial.h>

#define LED 13
#define ENDS 0

void setup()
{
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  int val = analogRead(ENDS);
  int ledPower = map(val, 1, 1024, 0, 254);
  
  String stringOne = "Sensor value: ";
  Serial.println(stringOne + ledPower);
  analogWrite(LED, ledPower);
}
