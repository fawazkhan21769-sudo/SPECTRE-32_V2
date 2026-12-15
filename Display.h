#pragma once
#include <U8g2lib.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);

void header(const char* title) {
  oled.clearBuffer();
  oled.setFont(u8g2_font_6x10_tf);
  oled.drawStr(0, 10, title);
  oled.drawHLine(0, 13, 128);
}

void line(int n, const String& s) {
  oled.drawStr(0, 24 + n * 10, s.c_str());
}

void finish() {
  oled.sendBuffer();
}