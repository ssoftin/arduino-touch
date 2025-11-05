#include "HID.h"
#include "PluggableUSB.h"


void setup() {
  Serial.begin(9600);
}

void loop() {

  touch();
  delay(5);
}

