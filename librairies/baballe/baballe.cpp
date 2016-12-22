/*
baballe.cpp
Dernière modification : 15/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie contenant l'application Baballe

- Version de l'application : 1.0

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
	BaballeSerial::begin(115200);
	BaballeSerial::setVerboseLevel(DEBUG);

	BaballeSerial::print("Baballe MoT - version ", INFO, false);
	BaballeSerial::print(VERSION, INFO, true);
	BaballeSerial::print("Initialisation de la Baballe..", INFO, true);

	/*Initialisation du bouton*/
	BaballeButton::init();

	/*Initialisation des LEDs*/
	BaballeLED::init();

	/*Initialisation du Wifi*/
	BaballeWIFI::init("Baballe_001", "");
	BaballeSerial::print("Wifi Ok", DEBUG, true);

	/*Initialisation du webserver*/
	BaballeWebserver::init();
	BaballeSerial::print("Webserver Ok", DEBUG, true);

	/*Initialisation du protocole Bonjour/Zeroconf*/
	BaballeBonjour::init("Baballe_001");
	BaballeSerial::print("Bonjour Ok", DEBUG, true);

	/*Ajout du service HTTP*/
	BaballeBonjour::addService("http", 80, false);

	/*Initialisation du script*/
	BaballeScript::init();
	BaballeSerial::print("Script Ok", DEBUG, true);

	BaballeSerial::print("Ok", INFO, true);
	/*Affichage de la configuration*/

	/*On fait clignoter la LED une fois pour indiquer la fin de l'initialisation*/
	BaballeLED::setCouleur(BLUE);
	delay(1000);
	BaballeLED::setCouleur(OFF);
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
	BaballeButton::run();
	yield();
	if(BaballeButton::getState()){
		BaballeButton::setState(false);
		BaballeScript::run();
		yield();
	}
	BaballeWebserver::run();
}
