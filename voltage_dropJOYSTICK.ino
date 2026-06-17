int UpDown = 0;
int LeftRight = 0;

void setup() {
  Serial.begin(9600);
  pinMode (8, OUTPUT);
  pinMode (6, OUTPUT);
  pinMode (12, OUTPUT);
  pinMode (2, OUTPUT);

}

void loop() {
  UpDown = analogRead (A0);
  LeftRight = analogRead (A1);
  Serial.print ("UpDown = ");
  Serial.print (UpDown, DEC);
  Serial.print (", LeftRight = ");
  Serial.println(LeftRight, DEC);
  delay (200);

  if (UpDown > 550)
  {
  digitalWrite(8, HIGH);
  digitalWrite(6, LOW);
  digitalWrite(12, HIGH);
  digitalWrite(2, LOW);
  }
  else if (UpDown < 450)
  {
    digitalWrite(6, HIGH);
    digitalWrite(8, LOW);
    digitalWrite(2, HIGH);
    digitalWrite(12, LOW);
  }
  else
  {
    digitalWrite(8, LOW);
    digitalWrite(12, LOW);
  }
}
