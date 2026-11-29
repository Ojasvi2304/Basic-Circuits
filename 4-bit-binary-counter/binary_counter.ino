int led[] = {2, 3, 4, 5};

void setup() 
{
  for (int i=0;i<4;++i)
  {
    pinMode(led[i],OUTPUT);
  }
}

void loop() 
{
  for (int num=0;num<16;++num) 
  {
    for (int i=0;i<4;++i) 
    {
      int bitValue=(num >> i) & 1;
      digitalWrite(led[i],bitValue);
    }
    delay(700);
  }
}
