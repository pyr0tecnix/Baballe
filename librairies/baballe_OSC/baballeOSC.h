/*
baballeOSC.h
Dernière modification : 18/06/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie contenant les fonctions relatives à l'OSC

Librairie utilisée : OSC for Arduino and Related Microcontrollers 1.3c
Lien : http://cnmat.berkeley.edu/oscuino
https://github.com/CNMAT/OSC


Glossaire des trames :

/baballe_led/         Passe la led i à l'état actif (cache devant la lentille du VP)
/baballe_statut       Renvoie la valeur du rapport cyclique de la LED (0, 255)
/baballe_reboot/      Reboot la baballe
/baballe_ping/        La baballe renvoie pong
/baballe_test/        Lance la procédure de test de la LED

Méthodes
  Publiques

  - Constructeur : Non utilisé, la classe est statique
  - init(IPAddress master_osc_Ip, unsigned int master_osc_Port, IPAddress baballe_osc_Ip, unsigned int baballe_osc_Port, IPAddress mask, IPAddress gateway, const char* ssid, const char* pwd);
    Initialisation de la communication OSC.
    Paramètres :
    1. Addresse IP du master. Appareil à qui la baballe enverra les trames OSC
    2. Port utilisé par le master pour recevoir des trames OSC
    3. Addresse IP du shutter
    4. Port utilisé par la baballe pour recevoir des trames OSC
    5. Addresse MAC du module Ethernet du shutter
    Retour : True si l'initialisation s'est bien passée, false sinon

    - void receive() : Réception des trames OSC via le socket UDP
    - void send(OSCMessage &msg) : Permet d'envoyer des messages OSC via UDP

    Privés
    - led(OSCMessage &msg, int addressOffset) :
    - statut(OSCMessage &msg, int addressOffset) :
    - ping(OSCMessage &msg, int addressOffset) :
    - test(OSCMessage &msg, int addressOffset) :
    - reboot(OSCMessage &msg, int addressOffset) : 
*/

#ifndef baballeOSC
#define baballeOSC

/*Librairie qui gère le WiFi*/
#include <ESP8266WiFi.h>
/*Librairie ESP qui gère l'UDP*/
#include <WiFiUDP.h>
/*Librairie OSC qui gére l'envoi et la réception de message*/
#include <OSCBundle.h>

/*Librairie gérant l'affichage sur la liaison série*/
#include <baballeSerial.h>
/*Librairie gérant les fonctions propres à l'ESP*/
#include <baballeCommande.h>
/*Librairie gérant les LEDs*/
#include <baballeLED.h>

class BaballeOSC
{
  public :
    /*Constructeur*/
    BaballeOSC();
    static bool init(IPAddress master_osc_Ip, unsigned int master_osc_Port, IPAddress baballe_osc_Ip, unsigned int baballe_osc_Port, IPAddress mask, IPAddress gateway, const char* ssid, const char* pwd);
    static void receive();
    static void send(OSCMessage &msg);

  private :

    static WiFiUDP             _udp;
    static IPAddress           _master_osc_Ip;
    static unsigned int        _master_osc_Port;

    /*Commandes OSC*/
    static void led(OSCMessage &msg, int addressOffset);
    static void statut(OSCMessage &msg, int addressOffset);
    static void ping(OSCMessage &msg, int addressOffset);
    static void test(OSCMessage &msg, int addressOffset);
    static void reboot(OSCMessage &msg, int addressOffset);

};

#endif
