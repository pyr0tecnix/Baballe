#include <SPI.h>
#include <OSCBundle.h>
#include <ArduinoJson.h>
#include <ESP8266WiFi.h>
#include <WiFiUDP.h>
#include <ESP8266mDNS.h>
#include <ESP8266WebServer.h>
#include <FS.h>
#include <ESP8266HTTPUpdateServer.h>

#include <baballe.h>
#include <baballeCommande.h>
#include <baballeSerial.h>
#include <baballeLED.h>
#include <baballeScript.h>
#include <baballeWIFI.h>
#include <baballeBonjour.h>
#include <baballeButton.h>
#include <moTOTA.h>

Baballe _baballe = Baballe();
void setup() {
  _baballe.init();
}

void loop() {
  _baballe.run();
}
