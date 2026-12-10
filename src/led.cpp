#include "led.h"

#include <Arduino.h>

namespace {
constexpr int LED_R = 4, LED_G = 16, LED_B = 17;
constexpr int LED_ON = LOW, LED_OFF = HIGH;  // the LED is wired active LOW
}  // namespace

void ledBegin() {
  for (int pin : {LED_R, LED_G, LED_B}) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LED_OFF);
  }
}

void ledSetLive(bool live) {
  digitalWrite(LED_R, LED_OFF);
  digitalWrite(LED_B, LED_OFF);
  digitalWrite(LED_G, live ? LED_ON : LED_OFF);
}
