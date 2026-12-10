#include <Arduino.h>

#include "display.h"
#include "format.h"

// TEMPORARY demo for Task 4: alternates the ON and OFF screens every 5 seconds
// so the artwork can be checked on the real board. Replaced in Task 5.

void setup() {
  Serial.begin(115200);
  displayBegin();
}

void loop() {
  displayShowState(true);
  displayShowStats(formatUptime(22 * 3600 + 43 * 60), formatViewers(1234));
  displayShowWarning(false);
  delay(5000);

  displayShowState(false);
  displayShowStats("---", "---");
  displayShowWarning(true);
  delay(5000);
}
