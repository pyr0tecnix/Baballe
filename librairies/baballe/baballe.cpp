/*
baballe.cpp
Dernière modification : 15/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie contenant l'application Baballe

- Version de l'application : 1.2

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


void Baballe::init() {

	const char *_ssid = "Baballe-MoT";
	const char *_password = "baballe";


	/*Initialisation de la liaison série*/
	MoTSerial::begin(115200);
	MoTSerial::setVerboseLevel(DEBUG);

	/*Initialisation du système de fichier*/
	MoTStorage::init();

	/*Chargement du Manifeste*/
	Manifest::load();

	MoTSerial::print("Chargement de la configuration", INFO, true);

	Manifest::print();
	/*Initialisation du bouton*/
	bouton.init(PIN_BUTTON);
	bouton.attachShortPress(shortPress);

	/*Initialisation des LEDs*/
	MoTLEDRGB::init(PIN_R, PIN_G, PIN_B);

	/*Initialisation du Wifi*/
	if (!MoTConfigWiFiAP::load()) {
		MoTSerial::print("Démarrage en mode dégradé suite à une erreur de chargement de la configuration AP", INFO, true);
		MoTWIFI::init(_ssid, _password, AP);
		/*Initialisation du protocole Bonjour/Zeroconf*/
		MoTBonjour::init(_ssid);
	}
	else {
		MoTConfigWiFiAP::print();
		MoTWIFI::init(MoTConfigWiFiAP::getWifiSSID(), MoTConfigWiFiAP::getWifiPassword(), AP);
		/*Initialisation du protocole Bonjour/Zeroconf*/
		MoTBonjour::init(MoTConfigWiFiAP::getWifiSSID());
	}

	/*Initialisation de l'OTA*/
	MoTOTA::init(&MoTWebserver::_server);

	/*Initialisation du webserver*/
	BaballeWebserver::init();
	MoTSerial::print("Webserver Ok", DEBUG, true);


	/*Ajout du service HTTP*/
	MoTBonjour::addService("http", 80, false);

	/*Initialisation du script*/
	BaballeScript::init(bouton);
	MoTSerial::print("Script Ok", DEBUG, true);

	MoTSerial::print("Ok", INFO, true);

	/*On fait clignoter la LED une fois pour indiquer la fin de l'initialisation en indiquant également l'état de la batterie*/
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
