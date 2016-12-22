#include "baballeWIFI.h"

/*Constructeur*/
BaballeWIFI::BaballeWIFI() {}


void BaballeWIFI::init(char* _ssid, char* _password){
  WiFi.softAP(_ssid, _password);
}

void BaballeWIFI::off() {
  WiFi.disconnect();
  WiFi.mode(WIFI_OFF);
  WiFi.forceSleepBegin();
}
