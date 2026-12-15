#pragma once
#include "Config.h"

int buttonEvent() {
  static bool raw[5] = {1, 1, 1, 1, 1};
  static bool stable[5] = {1, 1, 1, 1, 1};
  static uint32_t changed[5] = {};
  int event = -1;

  for (int i = 0; i < 5; i++) {
    bool v = digitalRead(BUTTONS[i]);
    if (v != raw[i]) {
      raw[i] = v;
      changed[i] = millis();
    }
    if (v != stable[i] && (millis() - changed[i] >= 30)) {
      stable[i] = v;
      if (!v && event < 0) {
        event = i;
      }
    }
  }
  return event;
}