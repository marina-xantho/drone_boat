int UpDown = 0;
int LeftRight = 0;

void setup() {
  Serial.begin(9600);
    // Pin 11 and 6 control my first motor, attached to the first relay in my circuit
    pinMode (11, OUTPUT);
    pinMode (9, OUTPUT);

    // Pins 12 and 2 control my second motor, attached to the second relay in my circuit
    pinMode (12, OUTPUT);
    pinMode (4, OUTPUT);

    // Pins 13 and 10 control my on off relay
    pinMode (10, OUTPUT);

}

void loop() {
    UpDown = analogRead (A0);
    LeftRight = analogRead (A1);
    Serial.print("UpDown = ");
    Serial.println(UpDown, DEC);
    Serial.print("LeftRight = ");
    Serial.println(LeftRight, DEC);

    digitalWrite(10, LOW);

    // FORWARDS
    if ((UpDown > 490) && (LeftRight > 1000))
    {
      digitalWrite(10, HIGH);
      digitalWrite(11, HIGH);
      digitalWrite(12, HIGH);
      digitalWrite(9, LOW);
      digitalWrite(4, LOW);
    }

    // BACKWARDS
    else if ((UpDown < 530) && LeftRight < 20)
    {
      digitalWrite(10, HIGH);
      digitalWrite(9, HIGH);
      digitalWrite(4, HIGH);
      digitalWrite(11, LOW);
      digitalWrite(12, LOW);
    }

    // RIGHT
    else if ((UpDown > 1000) && (LeftRight < 550))
    {
      digitalWrite(10, HIGH);
      digitalWrite(11, HIGH);
      digitalWrite(4, HIGH);
      digitalWrite(9, LOW);
      digitalWrite(12, LOW);
    }

    // LEFT
    else if ((UpDown < 20) && (LeftRight < 550))
    {
      digitalWrite(10, HIGH);
      digitalWrite(9, HIGH);
      digitalWrite(12, HIGH);
      digitalWrite(11, LOW);
      digitalWrite(4, LOW);
    }

    // NEUTRAL
    else
    {
      digitalWrite(10, LOW);
      digitalWrite(9, LOW);
      digitalWrite(4, LOW);
      digitalWrite(11, LOW);
      digitalWrite(12, LOW);
    }
}