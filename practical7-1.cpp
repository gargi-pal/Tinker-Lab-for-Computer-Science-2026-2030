int led=13;
int push_button=7;

void setup()
{
  pinMode(led, OUTPUT);
  pinMode(push_button, INPUT_PULLUP);
}

void loop()
{
  int buttonstatus=digitalRead(push_button);
  if (buttonstatus==HIGH)
  {
  	digitalWrite(led, HIGH);
  	delay(50000); // Wait for 1000 millisecond(s)in 1 sec
  }
  else
  {
    digitalWrite(led, LOW);
  	delay(1000); // Wait for 1000 millisecond(s)in 1 sec
  }
  
}
