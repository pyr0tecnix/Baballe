/*
Dernière modification : 15/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie contenant l'application Baballe

- Version de l'application : 1.0

Define

- Version de l'application : 1.0

Méthodes
Publiques

- Constructeur : Instanciation de l'objet baballe. Initialisation de l'attribut _config
- void init() : Initialise les modules selon la configuration
- void run() : Lance l'application et appelle les méthodes ayant besoin de tourner en boucle

*/

#ifndef baballe
#define baballe

#define VERSION ((const char*)"1.0")
// #define SSID ((const char*)"Baballe_001")
// #define PASSWORD ((const char*)"")

/*Gestion des commandes générales*/
#include <baballeCommande.h>

/*Gestion des messages série*/
#include <baballeSerial.h>

/*Gestion de la LED de notification*/
#include <baballeLED.h>

/*Gestion du bouton*/
#include <baballeButton.h>

/*Gestion du script*/
#include <baballeScript.h>

/*Gestion de Bonjour/Zeroconf*/
#include <baballeBonjour.h>

/*Gestion du WIFI*/
#include <baballeWIFI.h>

/*Gestion du webserver*/
#include <baballeWebserver.h>

class Baballe {

public:
  /*Constructeur*/
  Baballe();

  void init();
  void run();

};
#endif
