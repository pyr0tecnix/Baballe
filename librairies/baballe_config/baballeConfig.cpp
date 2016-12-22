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
    - byte*        getBaballeOscMac() : Renvoie l'adresse MAC du module Ethernet de la baballe
    - char*        getBaballeBonjourName() : Renvoie l'identifiant Bonjour du baballe
    - char*        getBaballeBonjourServiceOSCName() : Renvoie le nom du service OSC présent sur la baballe
    - bool         getBaballeType() : Renvoie le type de baballe sélectionné

    - void setBaballeOscIp(IPAddress) : Fixe l'adresse IP du baballe
    - void setMasterOscIp(IPAddress) : Fixe l'adresse IP du Master
    - void setBaballeOscPort(unsigned int) : Fixe le port utilisé par le baballe pour communiquer en OSC
    - void setMasterOscPort(unsigned int) : Fixe le port utilisé par le master pour communiquer en OSC
    - void setBaballeBonjourName(char*) : Fixe l'identifiant Bonjour du baballe
    - void setBaballeBonjourServiceOSCName(char*) : Fixe le nom du service OSC présent sur la baballe

    - void print() : Affiche la configuration actuelle
    - void store() : Enregistre la configuration dans l'EEPROM
    - void load() : Charge la configuration stockée en EEPROM
*/

#include "baballeConfig.h"
BaballeConfig::BaballeConfig() {}

/*Initialisation des variables statiques*/


IPAddress     BaballeConfig::_baballe_osc_Ip;
IPAddress     BaballeConfig::_master_osc_Ip;
IPAddress     BaballeConfig::_baballe_wifi_passerelle = IPAddress(192, 168, 0, 1);
IPAddress     BaballeConfig::_baballe_wifi_masque = IPAddress(255, 255, 255, 0);

unsigned int  BaballeConfig::_baballe_osc_Port = 0;
unsigned int  BaballeConfig::_master_osc_Port = 0;
char          BaballeConfig::_baballe_bonjour_name[LUCIOLEBONJOURNAMESIZE];
char          BaballeConfig::_baballe_wifi_ssid[SSIDSIZE];
char          BaballeConfig::_baballe_wifi_password[PASSWORDSIZE];
/*Getter*/
IPAddress    BaballeConfig::getBaballeOscIp(){return _baballe_osc_Ip;}
IPAddress    BaballeConfig::getMasterOscIp(){return _master_osc_Ip;}
IPAddress    BaballeConfig::getBaballeWifiMasque(){return _baballe_wifi_masque;}
IPAddress    BaballeConfig::getBaballeWifiPasserelle(){return _baballe_wifi_passerelle;}

unsigned int BaballeConfig::getBaballeOscPort(){return _baballe_osc_Port;}
unsigned int BaballeConfig::getMasterOscPort(){return _master_osc_Port;}
char*        BaballeConfig::getBaballeBonjourName(){return _baballe_bonjour_name;}
char*        BaballeConfig::getBaballeWifiSSID() {return _baballe_wifi_ssid;}
char*        BaballeConfig::getBaballeWifiPassword() {return _baballe_wifi_password;}

boolean BaballeConfig::init() {
  BaballeSerial::print("(BaballeConfig) init", STACK, true);
  BaballeSerial::print("Initialisation de la configuration..", INFO, false);
  if (!SPIFFS.begin()) {
    BaballeSerial::print("Echec du montage du système de fichier.", ERROR, true);
    return false;
  }
  BaballeSerial::print("Ok", INFO, true);
  return true;
}

/*Setter*/

void BaballeConfig::setBaballeOscIp(IPAddress ip) {
  BaballeSerial::print("(BaballeConfig) setBaballeOscIp", STACK, true);
  BaballeSerial::print("Set _baballe_osc_Ip.. ", DEBUG, false);
  _baballe_osc_Ip = ip;
  BaballeSerial::print("Ok", DEBUG, true);
}

void BaballeConfig::setMasterOscIp(IPAddress ip) {
  BaballeSerial::print("(BaballeConfig) setMasterOscIp", STACK, true);
  BaballeSerial::print("Set _master_osc_Ip.. ", DEBUG, false);
  _master_osc_Ip = ip;
  BaballeSerial::print("Ok", DEBUG, true);
}

void BaballeConfig::setBaballeWifiPasserelle(IPAddress ip) {
  BaballeSerial::print("(BaballeConfig) setBaballeWifiPasserelle", STACK, true);
  BaballeSerial::print("Set _baballe_wifi_passerelle.. ", DEBUG, false);
  _baballe_wifi_passerelle = ip;
  BaballeSerial::print("Ok", DEBUG, true);
}

void BaballeConfig::setBaballeWifiMasque(IPAddress ip) {
  BaballeSerial::print("(BaballeConfig) setBaballeWifiMasque", STACK, true);
  BaballeSerial::print("Set _baballe_wifi_masque.. ", DEBUG, false);
  _baballe_wifi_masque = ip;
  BaballeSerial::print("Ok", DEBUG, true);
}

void BaballeConfig::setBaballeOscPort(unsigned int port) {
  BaballeSerial::print("(BaballeConfig) setBaballeOscPort", STACK, true);
  BaballeSerial::print("Set _baballe_osc_Port.. ", DEBUG, false);
  _baballe_osc_Port = port;
  BaballeSerial::print("Ok", DEBUG, true);
}

void BaballeConfig::setMasterOscPort(unsigned int port) {
  BaballeSerial::print("(BaballeConfig) setMasterOscPort", STACK, true);
  BaballeSerial::print("Set _master_osc_Port.. ", DEBUG, false);
  _master_osc_Port = port;
  BaballeSerial::print("Ok", DEBUG, true);
}

void BaballeConfig::setBaballeBonjourName(char* nom) {
  BaballeSerial::print("(BaballeConfig) setBaballeBonjourName", STACK, true);
  BaballeSerial::print("Set _baballe_bonjour_name.. ", DEBUG, false);
  sprintf(_baballe_bonjour_name, "%s", nom);
  BaballeSerial::print("Ok", DEBUG, true);
}

void BaballeConfig::setBaballeWifiSSID(char* ssid) {
  BaballeSerial::print("(BaballeConfig) setBaballeWifiSSID", STACK, true);
  BaballeSerial::print("Set _baballe_wifi_ssid.. ", DEBUG, false);
  sprintf(_baballe_wifi_ssid, "%s", ssid);
  BaballeSerial::print("Ok", DEBUG, true);
}

void BaballeConfig::setBaballeWifiPassword(char* pwd) {
  BaballeSerial::print("(BaballeConfig) setBaballeWifiPassword", STACK, true);
  BaballeSerial::print("Set _baballe_wifi_password.. ", DEBUG, false);
  sprintf(_baballe_wifi_password, "%s", pwd);
  BaballeSerial::print("Ok", DEBUG, true);
}


void BaballeConfig::print() {
  BaballeSerial::print("(BaballeConfig) print", STACK, true);
  BaballeSerial::print("Affichage du fichier de configuration", INFO, true);
  BaballeSerial::print("-- Baballe", INFO, true);

  BaballeSerial::print("-- RESEAU", INFO, true);

  BaballeSerial::print("SSID : ", INFO, false);
  BaballeSerial::print(_baballe_wifi_ssid, INFO, true);

  BaballeSerial::print("Mot de passe : ", INFO, false);
  BaballeSerial::print(_baballe_wifi_password, INFO, true);

  BaballeSerial::print("Masque : ", INFO, false);
  BaballeSerial::print(BaballeCommande::IPAddressToString(_baballe_wifi_masque), INFO, true);

  BaballeSerial::print("Passerelle : ", INFO, false);
  BaballeSerial::print(BaballeCommande::IPAddressToString(_baballe_wifi_passerelle), INFO, true);


  BaballeSerial::print("-- BONJOUR", INFO, true);

  BaballeSerial::print("ID Bonjour : ", INFO, false);
  BaballeSerial::print(_baballe_bonjour_name, INFO, true);

  BaballeSerial::print("-- OSC", INFO, true);

  BaballeSerial::print("Baballe IP : ", INFO, false);
  BaballeSerial::print(BaballeCommande::IPAddressToString(_baballe_osc_Ip), INFO, false);
  BaballeSerial::print(":", INFO, false);
  BaballeSerial::print((int)_baballe_osc_Port, INFO, true);

  BaballeSerial::print("Master IP : ", INFO, false);
  BaballeSerial::print(BaballeCommande::IPAddressToString(_master_osc_Ip), INFO, false);
  BaballeSerial::print(":", INFO, false);
  BaballeSerial::print((int)_master_osc_Port, INFO, true);
  BaballeSerial::print("-----", INFO, true);

}


void BaballeConfig::store() {
  BaballeSerial::print("(BaballeConfig) store", STACK, true);
  BaballeSerial::print("Enregistrement de la configuration..", INFO, true);
  StaticJsonBuffer<2000> jsonBuffer;
  JsonObject& json = jsonBuffer.createObject();
  File configFile = SPIFFS.open("/config.json", "w");

  json["baballe_osc_Ip"] = BaballeCommande::IPAddressToString(_baballe_osc_Ip);
  json["master_osc_Ip"] = BaballeCommande::IPAddressToString(_master_osc_Ip);
  json["baballe_wifi_passerelle"] = BaballeCommande::IPAddressToString(_baballe_wifi_passerelle);
  json["baballe_wifi_masque"] = BaballeCommande::IPAddressToString(_baballe_wifi_masque);
  json["baballe_osc_Port"] = _baballe_osc_Port;
  json["master_osc_Port"] = _master_osc_Port;
  json["baballe_bonjour_name"] = _baballe_bonjour_name;
  json["baballe_wifi_ssid"] = _baballe_wifi_ssid;
  json["baballe_wifi_password"] = _baballe_wifi_password;
  if (!configFile) {
    BaballeSerial::print("Echec d'ouverture pour écriture du fichier de configuration.", ERROR, true);
    return;
  }
  json.printTo(Serial);
  BaballeSerial::print(" ", INFO, true);
  json.printTo(configFile);
  configFile.close();

  BaballeSerial::print("Ok", INFO, true);
}

bool BaballeConfig::load() {
  BaballeSerial::print("(BaballeConfig) load", STACK, true);
  char* t;
  const char* temp_0;
  const char* temp_1;
  const char* temp_2;
  const char* temp_3;
  const char* temp_4;
  const char* temp_5;
  const char* temp_6;

  char* ip0; //Variable temporaire de stockage du byte[0] des adresses IP
  char* ip1; //Variable temporaire de stockage du byte[1] des adresses IP
  char* ip2; //Variable temporaire de stockage du byte[2] des adresses IP
  char* ip3; //Variable temporaire de stockage du byte[3] des adresses IP

  StaticJsonBuffer<2000> jsonBuffer;

  BaballeSerial::print("Récupération de la configuration..", INFO, true);
  File configFile = SPIFFS.open("/config.json", "r");
  if (!configFile) {
    BaballeSerial::print("Echec d'ouverture pour lecture du fichier de configuration.", ERROR, true);
    return false;
  }

  size_t size = configFile.size();

  /*On lit le fichier par paquet de 512 octets*/
  std::unique_ptr<char[]> buf(new char[size]);
  configFile.readBytes(buf.get(), size);

  configFile.close();
  JsonObject& json = jsonBuffer.parseObject(buf.get());
  json.printTo(Serial);

  if (!json.success()) {
    BaballeSerial::print("Erreur lors du parse du fichier de configuration.", ERROR, true);
    return false;
  }
  BaballeSerial::print("Lecture des clés..", DEBUG, true);

  /*OSC*/
  temp_0 = json["baballe_osc_Ip"];
  ip0 = strtok_r(const_cast<char*>(temp_0), ".", &t); //Split la variable value en deux chaînes en utilisant comme séparateur le "." Renvoie la partie gauche et stock le reste dans le pointeur t
  ip1 = strtok_r(t, ".", &t);
  ip2 = strtok_r(t, ".", &t);
  ip3 = strtok_r(t, ".", &t);
  BaballeConfig::setBaballeOscIp(IPAddress(atoi(ip0), atoi(ip1), atoi(ip2), atoi(ip3)));
  BaballeConfig::setBaballeOscPort(json["baballe_osc_Port"]);

  temp_1 = json["master_osc_Ip"];
  ip0 = strtok_r(const_cast<char*>(temp_1), ".", &t);
  ip1 = strtok_r(t, ".", &t);
  ip2 = strtok_r(t, ".", &t);
  ip3 = strtok_r(t, ".", &t);
  BaballeConfig::setMasterOscIp(IPAddress(atoi(ip0), atoi(ip1), atoi(ip2), atoi(ip3)));
  BaballeConfig::setMasterOscPort(json["master_osc_Port"]);

  temp_2 = json["baballe_wifi_passerelle"];
  ip0 = strtok_r(const_cast<char*>(temp_2), ".", &t);
  ip1 = strtok_r(t, ".", &t);
  ip2 = strtok_r(t, ".", &t);
  ip3 = strtok_r(t, ".", &t);
  BaballeConfig::setBaballeWifiPasserelle(IPAddress(atoi(ip0), atoi(ip1), atoi(ip2), atoi(ip3)));

  temp_3 = json["baballe_wifi_masque"];
  ip0 = strtok_r(const_cast<char*>(temp_3), ".", &t);
  ip1 = strtok_r(t, ".", &t);
  ip2 = strtok_r(t, ".", &t);
  ip3 = strtok_r(t, ".", &t);
  BaballeConfig::setBaballeWifiMasque(IPAddress(atoi(ip0), atoi(ip1), atoi(ip2), atoi(ip3)));

  temp_4 = json["baballe_wifi_ssid"];
  BaballeConfig::setBaballeWifiSSID(const_cast<char*>(temp_4));

  temp_5 = json["baballe_wifi_password"];
  BaballeConfig::setBaballeWifiPassword(const_cast<char*>(temp_5));

  /*Bonjour*/
  temp_6 = json["baballe_bonjour_name"];
  BaballeConfig::setBaballeBonjourName(const_cast<char*>(temp_6));

  BaballeSerial::print("Ok", INFO, true);
  return true;
}
