int led=3;

void setup() 
{
  pinMode(led,OUTPUT);
}

void loop() 
{
  for(int bright=0;bright<256;bright+=35)
  {
    analogWrite(led,bright);
    delay(600);
  }
  for(int bright=255;bright>=0;bright-=35)
  {
    analogWrite(led,bright);
    delay(600);
  }
}
