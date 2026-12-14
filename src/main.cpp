#include <Arduino.h>

const int SENSOR_PIN = 4;
const int TRANSISTOR_PIN = 9;
const int DARK_LEVEL = 2999;
const int LIGHT_LEVEL = 3000;

bool isDark = false;

void setup()
{
  Serial.begin(115200);
  pinMode(TRANSISTOR_PIN, OUTPUT);
}

void loop()
{
  int light = analogRead(SENSOR_PIN);

  if (light < DARK_LEVEL)
  {
    isDark = true;
  }
  else if (light > LIGHT_LEVEL)
  {
    isDark = false;
  }

  digitalWrite(TRANSISTOR_PIN, isDark ? HIGH : LOW);

  delay(50);
}
