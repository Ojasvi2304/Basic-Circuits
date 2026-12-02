int Mypin=A3;
int readvalue;
float V2;
int pinred=12;
int pinblue=8;
int pingreen=2;
void setup() 
{
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(pinred,OUTPUT);
  pinMode(pinblue,OUTPUT);
  pinMode(pingreen,OUTPUT);
}

void loop() 
{
  // put your main code here, to run repeatedly:
  readvalue=analogRead(Mypin);
  V2=(5./1023.)*readvalue;
  Serial.println(V2);
  digitalWrite(pingreen, V2 <= 2.5);
  digitalWrite(pinblue, V2 > 2.5 && V2 <= 3.5);
  digitalWrite(pinred, V2 > 3.5);
  delay(250);
}
