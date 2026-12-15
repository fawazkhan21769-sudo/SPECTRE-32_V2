# SPECTRE32_V2

An open-source, 14-module dual-radio 2.4 GHz wireless auditing, Wi-Fi Channel State Information (CSI) motion radar, and Bluetooth Low Energy (BLE) tracker-detection instrument powered by the ESP32 and nRF24L01+ PA+LNA.

## Hardware Architecture
* **Primary MCU:** ESP32 (2.4 GHz Wi-Fi + BLE dual-mode radio)
* **Secondary Transceiver:** nRF24L01+ PA+LNA 2.4 GHz wireless module (HSPI bus)
* **Display:** 1.3-inch I2C OLED display for real-time telemetry and spectrum visualization
* **Storage:** SPI microSD card module for PCAP/log capture and session storage
* **Controls:** 5-button tactile navigation interface

## Core Capabilities (14 Modules)
* **Wi-Fi Auditing & Reconnaissance:** Multi-channel AP/station scanning, probe request sniffing, deauthentication testing, and captive portal simulation
* **Wi-Fi CSI Motion Radar:** Passive physical presence and motion sensing using 802.11 Channel State Information subcarrier variance
* **BLE Security & Tracker Detection:** AirTag/tracker signature scanning, advertisement inspection, and BLE HID payload emulation
* **2.4 GHz RF Spectrum Analysis:** Real-time channel occupancy sweeps and transceiver packet inspection via nRF24L01+

## Repository Contents
* **Technical Monograph (PDF):** Complete 17-page architectural breakdown, RF bench measurements, and empirical test results.
* **Firmware & Porting Roadmap:** Currently running on a breadboard prototype; actively porting to modular ESP32-S3 hardware for solder-free field deployment and native USB HID support.

## Disclaimer
Developed strictly for authorized wireless security research, academic coursework, and controlled lab demonstrations.
