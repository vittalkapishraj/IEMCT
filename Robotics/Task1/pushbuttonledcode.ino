void setup()
{
  pinMode(7,OUTPUT);
  pinMode(12,INPUT);
}

void loop()
{
  if (digitalRead(12)==HIGH)
  {digitalWrite(7,HIGH);}
  else
  {
    digitalWrite(7,LOW);
  }
}
