/*baballeConfig.h
Dernière modification : 04/09/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie ayant pour but de gérer la configuration

Méthodes
  Publiques

    - Constructeur : Instanciation de l'objet. Pas utilisé dans notre cas, la classe
      est statique

    - IPAddress getBaballeOscIp() : Renvoie l'adresse IP du baballe
    - IPAddress getMasterOscIp() : Renvoie l'adresse IP du Master
    - unsigned int getBaballeOscPort() : Renvoie le port utilisé par le baballe pour communiquer en OSC
    - unsigned int getMasterOscPort() : Renvoie le port utilisé par le master pour communiquer en OSC
    - byte*        getBaballeOscMac() : Renvoie l'adresse MAC du module Ethernet du baballe
    - char*        getBaballeBonjourName() : Renvoie l'identifiant Bonjour du baballe
    - char*        getBaballeBonjourServiceOSCName() : Renvoie le nom du service OSC présent sur le baballe
    - bool         getBaballeType() : Renvoie le type de baballe sélectionné

    - void setBaballeOscIp(IPAddress) : Fixe l'adresse IP du baballe
    - void setMasterOscIp(IPAddress) : Fixe l'adresse IP du Master
    - void setBaballeOscPort(unsigned int) : Fixe le port utilisé par le baballe pour communiquer en OSC
    - void setMasterOscPort(unsigned int) : Fixe le port utilisé par le master pour communiquer en OSC
    - void setBaballeBonjourName(char*) : Fixe l'identifiant Bonjour du baballe
    - void setBaballeBonjourServiceOSCName(char*) : Fixe le nom du service OSC présent sur le baballe
    - void setBaballeType(bool) : Sélectionne le type de baballe

    - void print() : Affiche la configuration actuelle
    - void store() : Enregistre la configuration dans l'EEPROM
    - bool load() : Charge la configuration stockée en EEPROM

Attributs
  Privé
    - IPAddress     _baballe_osc_Ip : Adresse IP du baballe
    - IPAddress     _master_osc_Ip : Adresse IP du master OSC
    - byte          _baballe_osc_Mac[6] : Adresse MAC du module Ethernet du baballe
    - unsigned int  _baballe_osc_Port : Port utilisé par le baballe pour la communication OSC
    - unsigned int  _master_osc_Port : Port utilisé par le master pour la communication OSC
    - char         _baballe_bonjour_name[BaballeBONJOURNAMESIZE] : Identifiant Bonjour du baballe
    - char         _baballe_bonjour_service_osc_name[BaballeBONJOURSERVICENAMESIZE] : Nom du service OSC bonjour : _baballe_bonjour_name._osc
    - bool         _baballe_type : Type de baballe, true => baballe classique, false => baballe volante
*/

#ifndef baballeConfig
#define baballeConfig
#include <Ethernet.h>
#include <String.h>
#include <baballeSerial.h>
#include <baballeCommande.h>
#include <ArduinoJson.h>
#include "FS.h"

#define LUCIOLEBONJOURNAMESIZE 50
#define SSIDSIZE 50
#define PASSWORDSIZE 50


class BaballeConfig {

  public:
    BaballeConfig();

    /*Getter*/
    static IPAddress    getBaballeOscIp();
    static IPAddress    getMasterOscIp();
    static IPAddress    getBaballeWifiMasque();
    static IPAddress    getBaballeWifiPasserelle();

    static unsigned int getBaballeOscPort();
    static unsigned int getMasterOscPort();
    static char*        getBaballeBonjourName();
    static char*        getBaballeWifiSSID();
    static char*        getBaballeWifiPassword();

    /*Setter*/
    static void setBaballeOscIp(IPAddress ip);
    static void setMasterOscIp(IPAddress ip);
    static void setBaballeWifiPasserelle(IPAddress ip);
    static void setBaballeWifiMasque(IPAddress ip);

    static void setBaballeOscPort(unsigned int port);
    static void setMasterOscPort(unsigned int port);
    static void setBaballeBonjourName(char* nom);
    static void setBaballeWifiSSID(char* ssid);
    static void setBaballeWifiPassword(char* pwd);

    static boolean init();
    static void store();
    static bool load();
    static void print();


  private:
    static IPAddress     _baballe_osc_Ip;
    static IPAddress     _master_osc_Ip;
    static IPAddress     _baballe_wifi_passerelle;
    static IPAddress     _baballe_wifi_masque;
    static unsigned int  _baballe_osc_Port;
    static unsigned int  _master_osc_Port;
    static char          _baballe_bonjour_name[];
    static char          _baballe_wifi_ssid[];
    static char          _baballe_wifi_password[];
};
#endif
