/*baballeWebserver.cpp
Dernière modification : 15/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie ayant pour but de gérer le serveur web.

Méthodes
  Publiques

    - Constructeur : Instanciation de l'objet. Pas utilisé dans notre cas, la classe
      est statique
    - void init() : Initialise le serveur web et les différentes routes
    - void run() : Permet de recevoir les requêtes des navigateurs web. La méthode doit être appelée dans la méthode loop de l'ESP
	  - String getContentType(string filename) : Renvoie le type du fichier, text/html, image/png...
    - bool handleFileRead(String path) : Lit le fichier situé à l'adresse path
    - void handleFileUpload() : Permet d'uploader des fichiers sur la balle
    - void handleReadScript() : Permet de récupérer le script depuis le navigateur pour l'enregistrer sur la balle
    - void handleSendScript() : Permet de récupérer le script et de l'envoyer vers le navigateur
*/

#include "baballeWebserver.h"

BaballeWebserver::BaballeWebserver() {}

void BaballeWebserver::init(){
  MoTWebserver::initBegin();
  _server.on("/getscript", HTTP_POST, handleSendScript);
  _server.on("/setscript", HTTP_POST, handleReadScript);
  MoTWebserver::initEnd();
}

void BaballeWebserver::handleReadScript(){
  MoTSerial::print("Réception du script..", INFO, true);
  MoTSerial::print(_server.arg(0), DEBUG, true);
  MoTSerial::print("Ok", INFO, true);

  MoTSerial::print("Enregistrement du script", INFO, true);
  File scriptFile = SPIFFS.open("/script.json", "w");
  if (!scriptFile) {
    return;
  }
  scriptFile.print(_server.arg(0));
  scriptFile.close();
  MoTSerial::print("Ok", INFO, true);
  _server.send(200, "text/plain");
}


void BaballeWebserver::handleSendScript(){
  String data;
  MoTSerial::print("Récupération du script..", INFO, false);
  File scriptFile = SPIFFS.open("/script.json", "r");
  if (!scriptFile) {
    return;
  }
  while (scriptFile.available()) {
    data += (char)scriptFile.read();
  }
  scriptFile.close();
  MoTSerial::print("Ok", INFO, true);
  MoTSerial::print("Envoie du script..", INFO, true);
  MoTSerial::print(data, INFO, true);

  _server.send(200, "application/json", data);
  MoTSerial::print("Ok", INFO, true);
}


void BaballeWebserver::run() {
  MoTWebserver::run();
}

String BaballeWebserver::getContentType(String filename){
  MoTSerial::print(filename, INFO, true);
  return MoTWebserver::getContentType(filename);
}

bool BaballeWebserver::handleFileRead(String path){
  MoTSerial::print(path, INFO, true);
  return MoTWebserver::handleFileRead(path);
}

void BaballeWebserver::handleFileUpload(){
  return MoTWebserver::handleFileUpload();
}
