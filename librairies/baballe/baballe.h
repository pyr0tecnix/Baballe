/*
Dernière modification : 14/01/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie contenant l'application Baballe

- Version de l'application : 1.2

Define

- Version de l'application : 1.2

Méthodes
Publiques

- Constructeur : Instanciation de l'objet baballe. Initialisation de l'attribut _config
- void init() : Initialise les modules selon la configuration
- void run() : Lance l'application et appelle les méthodes ayant besoin de tourner en boucle

*/

#ifndef baballe
#define baballe


#define PIN_R 12
#define PIN_G 13
#define PIN_B 14
#define PIN_BUTTON 4
#define PIN_DRIVE 5

/*Gestion des commandes générales*/
#include <moTCommande.h>

/*Gestion des messages série*/
#include <moTSerial.h>

/*Gestion de la LED de notification*/
#include <moTLED.h>

/*Gestion du bouton*/
#include <moTButton.h>

/*Gestion du script*/
#include <baballeScript.h>

/*Gestion de Bonjour/Zeroconf*/
#include <ESP8266mDNS.h>

/*Gestion de la configuration*/
#include <moTConfig.h>

/*Gestion du WIFI*/
#include <moTWIFI.h>

/*Gestion du webserver*/
#include <baballeWebserver.h>

/*Gestion de l'OTA*/
#include <moTOTA.h>

/*Gestion de la batterie*/
#include <moTBatterie.h>

class Baballe {

public:
  /*Constructeur*/
  Baballe();

  void init();
  void run();

private:



};
#endif
