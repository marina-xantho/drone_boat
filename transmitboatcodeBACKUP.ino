// New transmit practice
#include <SoftwareSerial.h>

SoftwareSerial xbeeSerial(2, 3); // RX, TX

int UpDown = 0;
int LeftRight = 0;

void setup() 
{
  xbeeSerial.begin(9600);
  Serial.begin(9600);
}

void loop()
{
  // Read Joystick Values
  UpDown = analogRead (A0);
  LeftRight = analogRead (A1);

  // Serial.print("UpDown = ");
  // Serial.println(UpDown, DEC);
  // Serial.print("LeftRight = ");
  // Serial.println(LeftRight, DEC);
  delay (2000);

  // FORWARDS
  if ((UpDown > 490) && (LeftRight > 1000))
  {
    Serial.println("FORWARDS");
    // Send a message indicating to turn the LED on
    xbeeSerial.write('1');
    xbeeSerial.write('1');
    Serial.println("1");
  }
  // BACKWARDS
  else if ((UpDown < 530) && LeftRight < 20)
  {
    xbeeSerial.write('2');
    Serial.println("2");
    xbeeSerial.write('2');
  }
  // RIGHT
  else if ((UpDown > 1000) && (LeftRight < 550))
  {
    xbeeSerial.write('3');
    Serial.println("3");
    xbeeSerial.write('3');
  }
  // LEFT
  // LEFT CODE
  else if ((UpDown < 20) && (LeftRight < 550))
  {
    xbeeSerial.write('4');
    Serial.println("4");
    xbeeSerial.write('4');
  }
  else
  {
    xbeeSerial.write('0');
  }
  delay(100); // Wait for a second
}