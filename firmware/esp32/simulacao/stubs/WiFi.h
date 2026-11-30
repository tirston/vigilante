#pragma once
#include "Arduino.h"
#define WIFI_AP 2
struct SimIP { String toString() { return String("192.168.4.1"); } };
struct SimWiFi {
  void mode(int) {}
  bool softAP(const char *, const char *) { return true; }
  SimIP softAPIP() { return {}; }
  int softAPgetStationNum() { return 0; }
};
extern SimWiFi WiFi;
