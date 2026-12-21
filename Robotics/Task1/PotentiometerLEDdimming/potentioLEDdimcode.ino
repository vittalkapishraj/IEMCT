// C++ code
void setup()
{
  pinMode(A0,INPUT);
  pinMode(3, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  int potval=analogRead(A0);
  int val=map(potval,0,1023,0,255);
  analogWrite(3,val);
  Serial.println(potval);
  Serial.println(val);
  delay(100);
}
