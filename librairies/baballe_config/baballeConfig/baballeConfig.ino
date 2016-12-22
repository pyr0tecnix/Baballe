#include <SPI.h>
#include <Ethernet.h>

#include <baballeSerial.h>
#include <baballeConfig.h>
#include <baballeCommande.h>

BaballeSerial s = BaballeSerial();
BaballeConfig s_Config = BaballeConfig();

void setup() {

  s.begin(115200);
  s.setVerboseLevel(INFO);

  IPAddress s_IP(192, 168, 0, 42);
  IPAddress m_IP(192, 168, 0, 50);

  char ssid[20];
  sprintf(ssid, "TP-LINK_CE0C38");

  char pwd[20];
  sprintf(pwd, "");

  s_Config.init();

  s_Config.setBaballeOscIp(s_IP);
  s_Config.setMasterOscIp(m_IP);
  s_Config.setBaballeOscPort(8000);
  s_Config.setMasterOscPort(9000);
  s_Config.setBaballeWifiSSID(ssid);
  s_Config.setBaballeWifiPassword(pwd);
  s_Config.setBaballeBonjourName("MoT-Baballe 01");
  s_Config.setBaballeType(false);

  s_Config.print();
  s_Config.store();
  s_Config.load();
  s_Config.print();

}


void loop() {
}
