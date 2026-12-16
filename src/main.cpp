#include <Arduino.h>
#include "button.h"

const int SENSOR_PIN = 4;
const int RELAY_PIN = 10;
const int MODE_LED_PIN = 11;
const int RELAY_BUTTON_PIN = 12;
const int MODE_BUTTON_PIN = 13;

const int DARK_LEVEL = 2999;
const int LIGHT_LEVEL = 3000;
const unsigned long SENSOR_PERIOD_MS = 50;

Button modeButton(MODE_BUTTON_PIN);
Button relayButton(RELAY_BUTTON_PIN);

bool manualMode = false;
bool relayOn = false;
bool isDark = false;

void setMode(bool manual)
{
  manualMode = manual;
  digitalWrite(MODE_LED_PIN, manual ? HIGH : LOW);
  Serial.println(manual ? "Mode: MAN" : "Mode: AUTO");
}

void setRelay(bool on)
{
  if (on == relayOn)
    return;

  relayOn = on;
  digitalWrite(RELAY_PIN, on ? HIGH : LOW);
  Serial.println(on ? "Relay: ON" : "Relay: OFF");
}

void updateDarkness()
{
  static unsigned long lastReadMs = 0;
  if (millis() - lastReadMs < SENSOR_PERIOD_MS)
    return;
  lastReadMs = millis();

  int light = analogRead(SENSOR_PIN);
  if (light < DARK_LEVEL)
    isDark = true;
  else if (light > LIGHT_LEVEL)
    isDark = false;
}

void setup()
{
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(MODE_LED_PIN, OUTPUT);
  modeButton.begin();
  relayButton.begin();
  setMode(false);
}

void loop()
{
  if (modeButton.isPressed())
    setMode(!manualMode);

  if (relayButton.isPressed() && manualMode)
    setRelay(!relayOn);

  updateDarkness();

  if (!manualMode)
    setRelay(isDark);
}
