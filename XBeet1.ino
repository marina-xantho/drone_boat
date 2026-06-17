#include <SoftwareSerial.h>
// RECIEVING
SoftwareSerial XBee (2, 3); // RX, TX

void setup()
{
  pinMode(13, OUTPUT);
  Serial.begin(9600);
  XBee.begin(9600);
}

void loop()
{
  if (XBee.available() > 0) 
  {
    Serial.println("xbee available");
    char receivedChar = XBee.read();
    if (receivedChar == '1') 
    {
      Serial.println("xbee recieved");
      Serial.println(receivedChar);
      digitalWrite(13, HIGH); // Turn on the LED
      delay(1000); // Keep the LED on for a second
      digitalWrite(13, LOW);
    }
    if (receivedChar == '2')
    {
      Serial.println("xbee recieved");
      Serial.println(receivedChar);
    }
  }
}