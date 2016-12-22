#include <SPI.h>
#include <ESP8266WiFi.h>
#include <OSCBundle.h>
#include <WiFiUDP.h>

#include <baballeSerial.h>
#include <baballeOSC.h>
#include <baballeCommande.h>
#include <baballeLED.h>

AtlasOSC s_OSC = AtlasOSC();
AtlasSerial s = AtlasSerial();
IPAddress s_IP(192, 168, 0, 9);
IPAddress m_IP(192, 168, 0, 50);
IPAddress gateway(192,168,0,1);
IPAddress mask(255,255,255,0);
const char* ssid     = "TP-LINK_CE0C38";
const char* password = "";
void setup() {

  s.begin(115200);
  s.setVerboseLevel(DEBUG);
  s_OSC.init(m_IP, 9000, s_IP, 800, mask, gateway, ssid, password);
}


void loop() {
  s_OSC.receive();
}
