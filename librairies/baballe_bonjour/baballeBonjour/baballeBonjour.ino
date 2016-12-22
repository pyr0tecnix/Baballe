#include <SPI.h>
#include <ESP8266WiFi.h>
#include <OSCBundle.h>
#include <WiFiUDP.h>

#include <baballeSerial.h>
#include <baballeOSC.h>
#include <baballeCommande.h>
#include <baballeBonjour.h>


BaballeOSC s_OSC = BaballeOSC();
BaballeSerial s = BaballeSerial();
BaballeBonjour s_Bonjour = BaballeBonjour();

IPAddress s_IP(192, 168, 0, 9);
IPAddress m_IP(192, 168, 0, 50);
IPAddress gateway(192,168,0,1);
IPAddress mask(255,255,255,0);
const char* ssid     = "TP-LINK_CE0C38";
const char* password = "";

byte mac[] = {
  0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED
};

void setup() {

  s.begin(115200);
  s.setVerboseLevel(DEBUG);
  s_OSC.init(m_IP, 9000, s_IP, 7500, mask, gateway, ssid, password);
  s_Bonjour.init("MoT-Baballe-01");
  s_Bonjour.addService("osc", 7500, true);
}


void loop() {
  s_OSC.receive();
}
