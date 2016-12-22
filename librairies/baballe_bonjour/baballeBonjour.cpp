/*baballeBonjour.cpp
Dernière modification : 15/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie ayant pour but la gestion du protocole Bonjour/Zeroconf


Méthodes
  Publiques

    - Constructeur : Instanciation de l'objet. Pas utilisé dans notre cas, la classe
      est statique
    - bool init(char* bonjourName) : Initialise le protocole bonjour avec le nom bonjourName qui identifiera l'appareil sur le réseau
      Renvoie true si tout s'est bien passé et false dans le cas contraire
    - void bool addService(char* serviceName, unsigned int port, bool UDPorTCP) : Déclare le service serviceName
      sur le port port et indique si c'est de l'UDP (UDPorTCP = true) ou du TCP (UDPorTCP = false)
      Renvoie true si tout c'est bien passé et false dans le cas contraire
*/

#include "baballeBonjour.h"

BaballeBonjour::BaballeBonjour() {}

bool BaballeBonjour::init(char* bonjourName) {
  return (MDNS.begin(bonjourName) != 0) ? true : false;
}

bool BaballeBonjour::addService(char* serviceName, unsigned int port, bool UDPorTCP){
  MDNS.addService(serviceName, ((UDPorTCP) ? "udp" : "tcp"), port);
  return true;
}
