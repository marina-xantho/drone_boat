// Recieving Motor code

#include <SoftwareSerial.h>

SoftwareSerial XBee(2, 3); // RX, TX

int UpDown = 0;
int LeftRight = 0;

void setup()
{
  XBee.begin(9600);
  Serial.begin(9600);
  // Pin 11 and 9 control my first motor, attached to the first relay in my circuit
  pinMode (11, OUTPUT);
  pinMode (9, OUTPUT);

  // Pins 12 and 2 control my second motor, attached to the second relay in my circuit
  pinMode (12, OUTPUT);
  pinMode (4, OUTPUT);

  // Pin 10 controls my on off relay
  pinMode (10, OUTPUT);
}

void loop()
{
  char recieved = 0;
  if (XBee.available() > 0)
  {
    Serial.println("XBee available");
    char recieved = XBee.read();
    if (recieved == '1')
    {
      Serial.println("xbee recieved");
      Serial.println(recieved);
      digitalWrite(10, HIGH);
      digitalWrite(9, HIGH);
      digitalWrite(4, HIGH);
      digitalWrite(12, LOW);
      digitalWrite(11, LOW);
      delay(100);
    }
    else if (recieved == '2')
    {
      Serial.println("xbee recieved");
      Serial.println(recieved);
      digitalWrite(10, HIGH);
      digitalWrite(11, HIGH);
      digitalWrite(12, HIGH);
      digitalWrite(9, LOW);
      digitalWrite(4, LOW);
      delay(100);
    }
    else if (recieved == '3')
    {
      Serial.println("xbee recieved");
      Serial.println(recieved);
      digitalWrite(10, HIGH);
      digitalWrite(8, HIGH);
      digitalWrite(4, HIGH);
      digitalWrite(9, LOW);
      digitalWrite(12, LOW);
      delay(100);
    }
    else if (recieved == '4')
    {
      Serial.println("xbee recieved");
      Serial.println(recieved);
      digitalWrite(10, HIGH);
      digitalWrite(9, HIGH);
      digitalWrite(12, HIGH);
      digitalWrite(4, LOW);
      digitalWrite(8, LOW);
      delay(100);
    }
    else    
    {
      digitalWrite(10, LOW);
      digitalWrite(9, LOW);
      digitalWrite(4, LOW);
      digitalWrite(8, LOW);
      digitalWrite(12, LOW);
    }
  }
  delay(100);
}