#include <Servo.h>

Servo myServo;
int pb = 7;
int b_state = 0;

void setup()
{
  myServo.attach(9);
  pinMode(pb, INPUT_PULLUP);
}

void loop()
{
  b_state = digitalRead(pb);
  
  if (b_state == HIGH)
  {
    myServo.write(90);
    delay(3000);
  }
  else
  {
    myServo.write(0);
  }
}
