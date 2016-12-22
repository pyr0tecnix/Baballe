/*baballeCommande.cpp
Dernière modification : 18/06/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie ayant pour but de contenir les fonctions propres à la gestion de l'ESP
et des utilitaires

Méthodes

  Publiques
  - Constructeur : Instanciation de l'objet. Pas utilisé dans notre cas, la classe
  est statique
  - void reboot() : Reboot l'ESP après avoir attendu 1s
  - String IPAddressToString(IPAddress ip) : Convertit une adresse IP en String
  - String MACAddressToString(byte* mac) : Convertit un byte* en String
*/

#include "baballeCommande.h"

BaballeCommande::BaballeCommande() {}

void BaballeCommande::reboot() {
  delay(1000);
  ESP.restart();
}

String BaballeCommande::IPAddressToString(IPAddress ip) {
  String str = String(ip[0]);
  str += ".";
  str += String(ip[1]);
  str += ".";
  str += String(ip[2]);
  str += ".";
  str += String(ip[3]);
  return str;
}

String BaballeCommande::MACAddressToString(byte* mac) {
  /*Le 16 permet de préciser la base utilisée, l'hexadécimal ici*/
  String str = String(mac[0], 16);
  str += ":";
  str += String(mac[1], 16);
  str += ":";
  str+= String(mac[2], 16);
  str += ":";
  str +=String(mac[3], 16);
  str += ":";
  str +=String(mac[4], 16);
  str += ":";
  str +=String(mac[5], 16);
  return str;
}
