#include "HID.h"
#include "PluggableUSB.h"


void setup() {
  Serial.begin(9600);
}

void loop() {

  touch_timeout();
  delay(5);
}

