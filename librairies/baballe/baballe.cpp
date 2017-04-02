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

/*Déclaration des variables globales*/
MoTButton bouton = MoTButton();
bool start = false;

void shortPress(void *data) {
	start = true;
}

void longPress(void *data) {
	if(bouton._softTouch) {
		MoTSerial::print("Appui long ", INFO, true);
		if(MoTBatterie::getStatut() == 0) {
			MoTLEDRGB::setCouleur(OFF);
			MoTLEDRGB::setCouleur(GREEN);
			delay(1000);
			MoTLEDRGB::setCouleur(OFF);
		}
		else if(MoTBatterie::getStatut() == 1) {
			MoTLEDRGB::setCouleur(OFF);
			MoTLEDRGB::setCouleur(YELLOW);
			delay(1000);
			MoTLEDRGB::setCouleur(OFF);
		}
		else {
			MoTLEDRGB::setCouleur(OFF);
			MoTLEDRGB::setCouleur(RED);
			delay(1000);
			MoTLEDRGB::setCouleur(OFF);
		}
		digitalWrite(PIN_DRIVE, LOW);
	}
}

void Baballe::init() {

	/*Initialisation de la liaison série*/
	MoTSerial::begin(115200);
	MoTSerial::setVerboseLevel(DEBUG);

	MoTSerial::print("Baballe MoT - version ", INFO, false);
	MoTSerial::print(VERSION, INFO, true);
	MoTSerial::print("Initialisation de la Baballe..", INFO, true);

	/*Initialisation du bouton*/
	bouton.init(PIN_BUTTON, true, PIN_DRIVE);
	bouton.attachShortPress(shortPress);
	bouton.attachLongPress(longPress);

	/*Initialisation des LEDs*/
	MoTLEDRGB::init(PIN_R, PIN_G, PIN_B);

	/*Initialisation du Wifi*/
	MoTWIFI::init("Baballe_001", "", AP);

	/*Initialisation du webserver*/
	BaballeWebserver::init();
	MoTSerial::print("Webserver Ok", DEBUG, true);

	/*Initialisation du protocole Bonjour/Zeroconf*/
	MoTBonjour::init("Baballe_001");

	/*Ajout du service HTTP*/
	MoTBonjour::addService("http", 80, false);

	/*Initialisation du script*/
	BaballeScript::init(bouton);
	MoTSerial::print("Script Ok", DEBUG, true);

	MoTSerial::print("Ok", INFO, true);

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
	bouton.run();
	BaballeWebserver::run();
	if(start) {
		BaballeScript::run();
		start = false;
		bouton.attachShortPress(shortPress);
	}
}
