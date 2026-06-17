#include <SoftwareSerial.h>
// TRANSMITTING

SoftwareSerial xbeeSerial(2, 3); // RX, TX

void setup() 
{
  xbeeSerial.begin(9600);
}

void loop()
{
  // Send a message indicating to turn the LED on
  xbeeSerial.write('1');
  delay(1000); // Wait for a second
}