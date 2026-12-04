  int potpin=A3;
  int bpin=6;
  int potVal;
  float LEDval;
void setup() 
{
  // put your setup code here, to run once:
  pinMode(potpin,INPUT);
  pinMode(bpin,OUTPUT);
  Serial.begin(9600);
}

void loop() 
{
  // put your main code here, to run repeatedly:
  potVal=analogRead(potpin);
  LEDval=(255./1023.)*potVal;
  analogWrite(bpin,LEDval);
  Serial.println(LEDval);
}
