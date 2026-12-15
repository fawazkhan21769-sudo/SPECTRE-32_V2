#pragma once
#include <Arduino.h>

constexpr uint8_t SDA_PIN = 21, SCL_PIN = 22, SD_CS = 5;
constexpr uint8_t BUTTONS[] = {25, 26, 27, 32, 33};

// nRF24L01+ HSPI Pins (SCK=14, MISO=12, MOSI=13)
constexpr uint8_t NRF_CE = 16;
constexpr uint8_t NRF_CSN = 15;