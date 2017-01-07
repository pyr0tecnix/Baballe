/*
baballeOSC.h
Dernière modification : 18/06/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie contenant les fonctions relatives à l'OSC

Librairie utilisée : OSC for Arduino and Related Microcontrollers 1.3c
Lien : http://cnmat.berkeley.edu/oscuino
https://github.com/CNMAT/OSC
*/


#include "baballeOSC.h"

/*Constructeur*/
BaballeOSC::BaballeOSC() {
}

/*Déclaration des attributs statiques*/
WiFiUDP BaballeOSC::_udp;
IPAddress BaballeOSC::_master_osc_Ip;
unsigned int  BaballeOSC::_master_osc_Port;

/*Buffer de réception des trames UDP*/
unsigned char packetBuffer[UDP_TX_PACKET_MAX_SIZE];

bool BaballeOSC::init(IPAddress master_osc_Ip, unsigned int master_osc_Port, IPAddress baballe_osc_Ip, unsigned int baballe_osc_Port, IPAddress mask, IPAddress gateway, const char* ssid, const char* pwd) {
  int nombreTentative = 0;
  MoTSerial::print("(baballeOSC) init", STACK, true);
  MoTSerial::print("Initialisation OSC...", DEBUG, false);
  _master_osc_Ip = master_osc_Ip;
  _master_osc_Port = master_osc_Port;

  MoTSerial::print("Connexion à ", DEBUG, false);
  MoTSerial::print(ssid, DEBUG, false);

  WiFi.config(baballe_osc_Ip, gateway, mask);
  WiFi.begin(ssid, pwd);
  do {
    WiFi.status();
    nombreTentative ++;
    delay(500);
    MoTSerial::print(".", DEBUG, false);
  }
  while(nombreTentative < 10);
  if(WiFi.status() != WL_CONNECTED) {
    return false;
  }
  if(!_udp.begin(baballe_osc_Port)) {
    MoTSerial::print("OSC - Echec initialisation", ERROR, true);
    MoTSerial::print("OSC - Vérifier que le câble wifi (lol) est bien branché, que l'adresse IP n'est pas déjà utilisée.", ERROR, true);
    return false;
  }
  MoTSerial::print(" Ok", INFO, true);

  MoTSerial::print("IP locale : ", DEBUG, false);
  MoTSerial::print(MotCommande::IPAddressToString(WiFi.localIP()), DEBUG, true);
  MoTSerial::print("Ok", DEBUG, true);

  return true;
}

void BaballeOSC::receive() {
  OSCMessage msgIN;
  int packetSize = _udp.parsePacket();
  if (packetSize)
  {
    MoTSerial::print("Réception d'un paquet de ", DEBUG, false);
    MoTSerial::print(packetSize, DEBUG, false);
    MoTSerial::print(" bits.", DEBUG, true);

    MoTSerial::print("De ", DEBUG, false);

    MoTSerial::print(MotCommande::IPAddressToString(_udp.remoteIP()), DEBUG, false);

    MoTSerial::print(", port ", DEBUG, false);
    MoTSerial::print(_udp.remotePort(), DEBUG, true);

    _udp.read(packetBuffer, UDP_TX_PACKET_MAX_SIZE);
    MoTSerial::print("Contenu : ", DEBUG, false);
    MoTSerial::print((char*)packetBuffer, DEBUG, true);
    /*Remplissage du message OSC avec le buffer UDP*/
    msgIN.fill(packetBuffer, packetSize);
    if(!msgIN.hasError()) {
      msgIN.route("/baballe_led", led);
      msgIN.route("/baballe_statut", statut);
      msgIN.route("/baballe_ping", ping);
      msgIN.route("/baballe_test", test);
      msgIN.route("/baballe_reboot", reboot);
    }
    else {
      MoTSerial::print("Erreur réception OSC : ", ERROR, false);
      MoTSerial::print(msgIN.getError(), ERROR, true);
    }
  }
}

void BaballeOSC::send(OSCMessage &msg) {
  MoTSerial::print("(baballeOSC) sendOSC", STACK, true);
  _udp.beginPacket(_master_osc_Ip, _master_osc_Port);
  msg.send(_udp);
  _udp.endPacket();
  msg.empty();
  MoTSerial::print("Message OSC envoyé", DEBUG, true);
}


/*OSC Commandes*/

void BaballeOSC::led(OSCMessage &msg, int addressOffset) {
  MoTSerial::print("(baballeOSC) led", STACK, true);
  MoTSerial::print("Pilotage de la LED : ", DEBUG, false);
  MoTSerial::print(msg.getFloat(0), DEBUG, true);
  MoTLEDRGB::setDuty((int)msg.getFloat(0));
  statut(msg, addressOffset);
}

void BaballeOSC::statut(OSCMessage &msg, int addressOffset) {
  MoTSerial::print("(baballeOSC) statut", STACK, true);
  unsigned int statutLED = MoTLEDRGB::statut();
  MoTSerial::print("Demande de statut de la LED : ", DEBUG, false);
  /*Envoie du statut de la LED*/
  OSCMessage message("/baballe_statut");
  message.add(statutLED);
  MoTSerial::print("Statut envoyé ", DEBUG, false);
  MoTSerial::print(message.getInt(0), DEBUG, true);
  send(message);
}

void BaballeOSC::ping(OSCMessage &msg, int addressOffset) {
  MoTSerial::print("(baballeOSC) ping", STACK, true);

  MoTSerial::print("Ping .. ", INFO, false);
  OSCMessage message("/baballe_pong");
  send(message);
  MoTSerial::print("Pong", INFO, true);
}

void BaballeOSC::test(OSCMessage &msg, int addressOffset) {
  MoTSerial::print("(baballeOSC) test", STACK, true);
  MoTLEDRGB::test();
}

void BaballeOSC::reboot(OSCMessage &msg, int addressOffset) {
  MoTSerial::print("(baballeOSC) reboot", STACK, true);
  MotCommande::reboot();
}
