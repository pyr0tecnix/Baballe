#include <SPI.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <FS.h>
#include <ESP8266HTTPUpdateServer.h>

#include <baballeSerial.h>
#include <baballeWIFI.h>
#include <baballeWebserver.h>
#include <moTOTA.h>

BaballeSerial s = BaballeSerial();
BaballeWebserver s_Web = BaballeWebserver();
BaballeWIFI s_WIFI = BaballeWIFI();

MoTOTA s_OTA = MoTOTA();

void setup() {

  s.begin(115200);
  s.setVerboseLevel(DEBUG);
  s_WIFI.init("baballe-001", "");
  s_Web.init();
}


void loop() {
  s_Web.run();
}
