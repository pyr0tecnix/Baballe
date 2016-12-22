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
  BaballeSerial::print("(baballeOSC) init", STACK, true);
  BaballeSerial::print("Initialisation OSC...", DEBUG, false);
  _master_osc_Ip = master_osc_Ip;
  _master_osc_Port = master_osc_Port;

  BaballeSerial::print("Connexion à ", DEBUG, false);
  BaballeSerial::print(ssid, DEBUG, false);

  WiFi.config(baballe_osc_Ip, gateway, mask);
  WiFi.begin(ssid, pwd);
  do {
    WiFi.status();
    nombreTentative ++;
    delay(500);
    BaballeSerial::print(".", DEBUG, false);
  }
  while(nombreTentative < 10);
  if(WiFi.status() != WL_CONNECTED) {
    return false;
  }
  if(!_udp.begin(baballe_osc_Port)) {
    BaballeSerial::print("OSC - Echec initialisation", ERROR, true);
    BaballeSerial::print("OSC - Vérifier que le câble wifi (lol) est bien branché, que l'adresse IP n'est pas déjà utilisée.", ERROR, true);
    return false;
  }
  BaballeSerial::print(" Ok", INFO, true);

  BaballeSerial::print("IP locale : ", DEBUG, false);
  BaballeSerial::print(BaballeCommande::IPAddressToString(WiFi.localIP()), DEBUG, true);
  BaballeSerial::print("Ok", DEBUG, true);

  return true;
}

void BaballeOSC::receive() {
  OSCMessage msgIN;
  int packetSize = _udp.parsePacket();
  if (packetSize)
  {
    BaballeSerial::print("Réception d'un paquet de ", DEBUG, false);
    BaballeSerial::print(packetSize, DEBUG, false);
    BaballeSerial::print(" bits.", DEBUG, true);

    BaballeSerial::print("De ", DEBUG, false);

    BaballeSerial::print(BaballeCommande::IPAddressToString(_udp.remoteIP()), DEBUG, false);

    BaballeSerial::print(", port ", DEBUG, false);
    BaballeSerial::print(_udp.remotePort(), DEBUG, true);

    _udp.read(packetBuffer, UDP_TX_PACKET_MAX_SIZE);
    BaballeSerial::print("Contenu : ", DEBUG, false);
    BaballeSerial::print((char*)packetBuffer, DEBUG, true);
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
      BaballeSerial::print("Erreur réception OSC : ", ERROR, false);
      BaballeSerial::print(msgIN.getError(), ERROR, true);
    }
  }
}

void BaballeOSC::send(OSCMessage &msg) {
  BaballeSerial::print("(baballeOSC) sendOSC", STACK, true);
  _udp.beginPacket(_master_osc_Ip, _master_osc_Port);
  msg.send(_udp);
  _udp.endPacket();
  msg.empty();
  BaballeSerial::print("Message OSC envoyé", DEBUG, true);
}


/*OSC Commandes*/

void BaballeOSC::led(OSCMessage &msg, int addressOffset) {
  BaballeSerial::print("(baballeOSC) led", STACK, true);
  BaballeSerial::print("Pilotage de la LED : ", DEBUG, false);
  BaballeSerial::print(msg.getFloat(0), DEBUG, true);
  BaballeLED::setDuty((int)msg.getFloat(0));
  statut(msg, addressOffset);
}

void BaballeOSC::statut(OSCMessage &msg, int addressOffset) {
  BaballeSerial::print("(baballeOSC) statut", STACK, true);
  unsigned int statutLED = BaballeLED::statut();
  BaballeSerial::print("Demande de statut de la LED : ", DEBUG, false);
  /*Envoie du statut de la LED*/
  OSCMessage message("/baballe_statut");
  message.add(statutLED);
  BaballeSerial::print("Statut envoyé ", DEBUG, false);
  BaballeSerial::print(message.getInt(0), DEBUG, true);
  send(message);
}

void BaballeOSC::ping(OSCMessage &msg, int addressOffset) {
  BaballeSerial::print("(baballeOSC) ping", STACK, true);

  BaballeSerial::print("Ping .. ", INFO, false);
  OSCMessage message("/baballe_pong");
  send(message);
  BaballeSerial::print("Pong", INFO, true);
}

void BaballeOSC::test(OSCMessage &msg, int addressOffset) {
  BaballeSerial::print("(baballeOSC) test", STACK, true);
  BaballeLED::test();
}

void BaballeOSC::reboot(OSCMessage &msg, int addressOffset) {
  BaballeSerial::print("(baballeOSC) reboot", STACK, true);
  BaballeCommande::reboot();
}
