/*
baballe.cpp
Dernière modification : 15/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie contenant l'application Baballe

- Version de l'application : 1.1

Méthodes
Publiques

- Constructeur : Instanciation de l'objet baballe. Initialisation de l'attribut _config
- void init() : Initialise les modules selon la configuration
- void run() : Lance l'application et appelle les méthodes ayant besoin de tourner en boucle

*/



#include "baballe.h"


Baballe::Baballe() {}



void Baballe::init() {

	/*Initialisation de la liaison série*/
	MoTSerial::begin(115200);
	MoTSerial::setVerboseLevel(DEBUG);

	MoTSerial::print("Baballe MoT - version ", INFO, false);
	MoTSerial::print(VERSION, INFO, true);
	MoTSerial::print("Initialisation de la Baballe..", INFO, true);

	/*Initialisation du bouton*/
	BaballeButton::init();

	/*Initialisation des LEDs*/
	MoTLEDRGB::init(PIN_R, PIN_G, PIN_B);

	/*Initialisation du Wifi*/
	MoTWIFI::init("Baballe_002", "", AP);

	/*Initialisation du webserver*/
	BaballeWebserver::init();
	MoTSerial::print("Webserver Ok", DEBUG, true);

	/*Initialisation du protocole Bonjour/Zeroconf*/
	MoTBonjour::init("Baballe_001");

	/*Ajout du service HTTP*/
	MoTBonjour::addService("http", 80, false);

	/*Initialisation du script*/
	BaballeScript::init();
	MoTSerial::print("Script Ok", DEBUG, true);

	MoTSerial::print("Ok", INFO, true);
	/*Affichage de la configuration*/

	/*On fait clignoter la LED une fois pour indiquer la fin de l'initialisation*/
	MoTLEDRGB::setCouleur(BLUE);
	delay(1000);
	MoTLEDRGB::setCouleur(OFF);
}


/*Lancement de l'application
Liste des modules ayant besoin d'un appel en boucle
- module webserver
- module bouton
- module script

Paramètes : aucun
Retour : aucun
*/
void Baballe::run() {
	// TODO : Bouton fonctionnel
	// BaballeButton::run();
	// yield();
	// if(BaballeButton::getState()){
	// 	BaballeButton::setState(false);
	// 	BaballeScript::run();
	// 	yield();
	// }
	BaballeWebserver::run();
}
