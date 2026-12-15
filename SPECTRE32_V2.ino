#include <Arduino.h>
#include <esp_arduino_version.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <WiFi.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
#include "Config.h"
#include "Display.h"
#include "Buttons.h"
#include "CustomPrograms.h"

const char* menu[] = {
  "WiFi discovery",
  "BLE discovery",
  "2.4GHz RF Sweep",
  "Stopwatch",
  "Counter",
  "SD status",
  "Button test",
  "OLED test",
  "System info",
  "RF Geiger DF",
  "WiFi CSI Radar",
  "Probe Leak",
  "2.4G HID Det",
  "Tracker Radar",
  "Captive Portal",
  "PCAP Audit",
  "WiFi Deauth"
};
constexpr int N = sizeof(menu) / sizeof(menu[0]);

int selected = 0, page = -1, count = 0, offset = 0;
uint32_t entered = 0, lastDraw = 0;
bool sdOK = false, bleReady = false;
String results[24];
int resultCount = 0;

void drawMenu() {
  header("SPECTRE-32 V2");
  int top = max(0, selected - 3);
  for (int i = top; i < min(N, top + 4); i++) {
    line(i - top, String(i == selected ? "> " : "  ") + menu[i]);
  }
  finish();
}

void scanWiFi() {
  header("Passive WiFi scan");
  line(0, "Please wait...");
  finish();
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  int n = WiFi.scanNetworks(false, true, true, 250);
  resultCount = min(24, max(0, n));
  for (int i = 0; i < resultCount; i++) {
    results[i] = WiFi.SSID(i).substring(0, 14) + " " + String(WiFi.RSSI(i));
  }
  WiFi.scanDelete();
  WiFi.mode(WIFI_OFF);
}

void scanBLE() {
  header("Passive BLE scan");
  line(0, "Please wait...");
  finish();
  if (!bleReady) {
    BLEDevice::init("");
    bleReady = true;
  }
  BLEScan* scan = BLEDevice::getScan();
  scan->setActiveScan(false);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  auto* r = scan->start(3, false);
  resultCount = r ? min(24, r->getCount()) : 0;
  for (int i = 0; i < resultCount; i++) {
    auto d = r->getDevice(i);
    results[i] = String(d.getName().c_str()).substring(0, 14) + " " + String(d.getRSSI());
  }
#else
  auto r = scan->start(3, false);
  resultCount = min(24, r.getCount());
  for (int i = 0; i < resultCount; i++) {
    auto d = r.getDevice(i);
    results[i] = String(d.getName().c_str()).substring(0, 14) + " " + String(d.getRSSI());
  }
#endif
  scan->clearResults();
}

void enterPage() {
  page = selected;
  entered = millis();
  offset = 0;
  count = 0;
  if (page == 0) scanWiFi();
  if (page == 1) scanBLE();
  if (page == 2) {
    startRFModule();
    drawRFModule();
  }
  if (page == 5) {
    SD.end();
    sdOK = SD.begin(SD_CS);
  }
  if (page == 9) {
    initGeigerDF();
    drawGeigerDF();
  }
  if (page == 10) {
    initCsiRadar();
    drawCsiRadar();
  }
  if (page == 11) {
    initProbeSniffer();
    drawProbeSniffer();
  }
  if (page == 12) {
    initHidDetector();
    drawHidDetector();
  }
  if (page == 13) {
    initTrackerRadar();
    drawTrackerRadar();
  }
  if (page == 14) {
    initCaptivePortal();
    drawCaptivePortal();
  }
  if (page == 15) {
    initWifiAudit();
    drawWifiAudit();
  }
  if (page == 16) {
    initWifiDeauth();
    drawWifiDeauth();
  }
}

void drawPage() {
  switch (page) {
    case 0:
    case 1:
      header(page == 0 ? "WiFi / RSSI dBm" : "BLE / RSSI dBm");
      if (!resultCount) line(0, "No results");
      for (int i = offset; i < min(resultCount, offset + 4); i++) {
        line(i - offset, results[i]);
      }
      finish();
      break;
    case 2:
      drawRFModule();
      break;
    case 3:
      stopwatch(millis() - entered);
      break;
    case 4:
      counter(count);
      break;
    case 5:
      header("SD status");
      line(0, sdOK ? "Card detected" : "No card / error");
      if (sdOK) line(1, String((unsigned long)(SD.cardSize() / 1048576ULL)) + " MB");
      line(3, "BACK: exit");
      finish();
      break;
    case 6:
      header("Button test");
      line(0, String("UP:") + !digitalRead(BUTTONS[0]) + " DOWN:" + !digitalRead(BUTTONS[1]));
      line(1, String("OK:") + !digitalRead(BUTTONS[2]));
      line(3, "BACK/HOME: exit");
      finish();
      break;
    case 7:
      header("OLED test");
      oled.drawFrame(0, 16, 128, 48);
      for (int i = 4; i < 124; i += 8) oled.drawBox(i, 20, 4, 28);
      finish();
      break;
    case 8:
      header("System info");
      line(0, String("CPU MHz: ") + getCpuFrequencyMhz());
      line(1, String("Heap: ") + ESP.getFreeHeap());
      line(2, String("Uptime s: ") + millis() / 1000);
      finish();
      break;
    case 9:
      drawGeigerDF();
      break;
    case 10:
      drawCsiRadar();
      break;
    case 11:
      drawProbeSniffer();
      break;
    case 12:
      drawHidDetector();
      break;
    case 13:
      drawTrackerRadar();
      break;
    case 14:
      drawCaptivePortal();
      break;
    case 15:
      drawWifiAudit();
      break;
    case 16:
      drawWifiDeauth();
      break;
  }
}

void setup() {
  for (auto p : BUTTONS) pinMode(p, INPUT_PULLUP);
  Wire.begin(SDA_PIN, SCL_PIN);
  oled.begin();
  SPI.begin(18, 19, 23, SD_CS);
  header("SPECTRE-32 V2");
  line(1, "Starting...");
  finish();
  delay(500);
  drawMenu();
}

void loop() {
  int b = buttonEvent();
  if (page < 0) {
    if (b == 0) selected = (selected + N - 1) % N;
    if (b == 1) selected = (selected + 1) % N;
    if (b == 2) enterPage();
    if (b >= 0 && page < 0) drawMenu();
  } else {
    if (b == 3 || b == 4) {
      if (page == 2) stopRFModule();
      if (page == 9) stopGeigerDF();
      if (page == 10) stopCsiRadar();
      if (page == 11) stopProbeSniffer();
      if (page == 12) stopHidDetector();
      if (page == 13) stopTrackerRadar();
      if (page == 14) stopCaptivePortal();
      if (page == 15) stopWifiAudit();
      if (page == 16) stopWifiDeauth();
      page = -1;
      drawMenu();
      return;
    }
    if (page == 9) {
      if (geigerMode == GEIGER_NRF_24) {
        if (b == 0 && geigerNrfCh < 125) { geigerNrfCh++; geigerPeakPct = 0; }
        if (b == 1 && geigerNrfCh > 0)   { geigerNrfCh--; geigerPeakPct = 0; }
        if (b == 2) {
          geigerMode = GEIGER_WIFI_LOCK;
          initGeigerDF();
        }
      } else {
        if (b == 0 || b == 1) {
          initGeigerDF();
        }
        if (b == 2) {
          geigerMode = GEIGER_NRF_24;
          initGeigerDF();
        }
      }
      updateGeigerDF();
      drawGeigerDF();
    }
    if (page == 10) {
      if (b == 2) {
        initCsiRadar();
      }
      updateCsiRadar();
      drawCsiRadar();
    }
    if (page == 11) {
      if (b == 0) probeScroll = max(0, probeScroll - 1);
      if (b == 1) probeScroll = min(max(0, probeCount - 4), probeScroll + 1);
      if (b == 2) { probeCount = 0; probeScroll = 0; }
      updateProbeSniffer();
      if (millis() - lastProbeDraw >= 120 || b >= 0) {
        lastProbeDraw = millis();
        drawProbeSniffer();
      }
    }
    if (page == 12) {
      if (b == 2) { hidBurstCount = 0; }
      updateHidDetector();
      drawHidDetector();
    }
    if (page == 13) {
      if (b == 0 || b == 1) {
        trackerMode = 1 - trackerMode;
        targetLocked = false;
        trkRssi = -100;
        lastTargetSeen = 0;
        strcpy(targetName, "SCANNING...");
      }
      if (b == 2 && lastTargetSeen > 0) {
        targetLocked = !targetLocked;
      }
      updateTrackerRadar();
      if (millis() - lastTrackerDraw >= 120 || b >= 0) {
        lastTrackerDraw = millis();
        drawTrackerRadar();
      }
    }
    if (page == 14) {
      updateCaptivePortal(b);
      static unsigned long lastPortalDraw = 0;
      if (millis() - lastPortalDraw >= 150 || b >= 0) {
        lastPortalDraw = millis();
        drawCaptivePortal();
      }
    }
    if (page == 15) {
      updateWifiAudit(b);
      static unsigned long lastAuditDraw = 0;
      if (millis() - lastAuditDraw >= 150 || b >= 0) {
        lastAuditDraw = millis();
        drawWifiAudit();
      }
    }
    if (page == 16) {
      updateWifiDeauth(b);
      static unsigned long lastDeauthDraw = 0;
      if (millis() - lastDeauthDraw >= 120 || b >= 0) {
        lastDeauthDraw = millis();
        drawWifiDeauth();
      }
    }
    if (page == 0 || page == 1) {
      if (b == 0) offset = max(0, offset - 1);
      if (b == 1) offset = min(max(0, resultCount - 4), offset + 1);
    }
    if (page == 2) {
      if (b == 2) {
        nrfMode = !nrfMode;
        drawRFModule();
      }
      stepRFModule();
    }
    if (page == 4) {
      if (b == 0) count++;
      if (b == 1) count--;
    }
    if (page != 2 && page != 9 && page != 10 && page != 11 && page != 12 && page != 13 && page != 14 && page != 15 && page != 16 && (millis() - lastDraw >= 100 || b >= 0)) {
      lastDraw = millis();
      drawPage();
    }
  }
  if (page != 2 && page != 9 && page != 10 && page != 11 && page != 12 && page != 13 && page != 14 && page != 15 && page != 16) delay(5);
}