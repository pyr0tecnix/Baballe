#include <SPI.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <FS.h>
#include <ESP8266HTTPUpdateServer.h>

#include <moTSerial.h>
#include <moTWIFI.h>
#include <baballeWebserver.h>
#include <moTOTA.h>

MoTSerial s = MoTSerial();
BaballeWebserver s_Web = BaballeWebserver();
MoTWIFI s_WIFI = MoTWIFI();

MoTOTA s_OTA = MoTOTA();

void setup() {

  s.begin(115200);
  s.setVerboseLevel(DEBUG);
  s_WIFI.init("baballe-001", "", AP);
  s_Web.init();
}


void loop() {
  s_Web.run();
}
