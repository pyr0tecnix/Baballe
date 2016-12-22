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

ESP8266WebServer server(80);
File file;


BaballeWebserver::BaballeWebserver() {}

void BaballeWebserver::init(){
  SPIFFS.begin();
  MoTOTA::init(&server);

  /*Définition des routes*/
  server.on("/", HTTP_GET, [](){
    if(!handleFileRead("/index.html")) server.send(404, "text/plain", "Fichier introuvable");
  });
  server.on("/getdata", HTTP_POST, handleSendScript);
  server.on("/setdata", HTTP_POST, handleReadScript);
  server.on("/upload", HTTP_POST, [](){ server.send(200, "text/plain", ""); }, handleFileUpload);

  server.onNotFound([](){if(!handleFileRead(server.uri()))server.send(404, "text/plain", "Fichier introuvable");});
  server.begin();
}

String BaballeWebserver::getContentType(String filename) {
  if(server.hasArg("download")) return "application/octet-stream";
  else if(filename.endsWith(".htm")) return "text/html";
  else if(filename.endsWith(".html")) return "text/html";
  else if(filename.endsWith(".css")) return "text/css";
  else if(filename.endsWith(".js")) return "application/javascript";
  else if(filename.endsWith(".png")) return "image/png";
  else if(filename.endsWith(".gif")) return "image/gif";
  else if(filename.endsWith(".jpg")) return "image/jpeg";
  else if(filename.endsWith(".ico")) return "image/x-icon";
  else if(filename.endsWith(".xml")) return "text/xml";
  else if(filename.endsWith(".pdf")) return "application/x-pdf";
  else if(filename.endsWith(".zip")) return "application/x-zip";
  else if(filename.endsWith(".gz")) return "application/x-gzip";
  return "text/plain";

}

bool BaballeWebserver::handleFileRead(String path){
  String contentType = getContentType(path);
  if(SPIFFS.exists(path)){
    File file = SPIFFS.open(path, "r");
    size_t sent = server.streamFile(file, contentType);
    file.close();
    return true;
  }
  return false;
}

void BaballeWebserver::handleFileUpload(){
  if(server.uri() != "/upload") return;
  HTTPUpload& upload = server.upload();
  if(upload.status == UPLOAD_FILE_START){
    String filename = upload.filename;
    if(!filename.startsWith("/")) filename = "/"+filename;
    BaballeSerial::print("Upload du fichier : ", INFO, false);
    BaballeSerial::print(filename, INFO, true);
    file = SPIFFS.open(filename, "w");
    filename = String();
  } else if(upload.status == UPLOAD_FILE_WRITE){
    if(file)
    file.write(upload.buf, upload.currentSize);
  } else if(upload.status == UPLOAD_FILE_END){
    if(file) {
      file.close();
    }
    BaballeSerial::print("Taille de l'upload : ", INFO, false);
    BaballeSerial::print(upload.totalSize, INFO, false);
    BaballeSerial::print(" octets", INFO, true);
    // BaballeLED::setCouleur(YELLOW);
    // delay(100);
    // BaballeLED::setCouleur(OFF);
  }
}

void BaballeWebserver::handleReadScript(){
  BaballeSerial::print("Réception du script..", INFO, true);
  BaballeSerial::print(server.arg(0), DEBUG, true);
  BaballeSerial::print("Ok", INFO, true);

  BaballeSerial::print("Enregistrement du script", INFO, true);
  File scriptFile = SPIFFS.open("/script.json", "w");
  if (!scriptFile) {
    return;
  }
  scriptFile.print(server.arg(0));
  scriptFile.close();
  BaballeSerial::print("Ok", INFO, true);
  server.send(200, "text/plain");
}


void BaballeWebserver::handleSendScript(){
  // String data = "{\"script\" :";
  String data;
  BaballeSerial::print("Récupération du script..", INFO, false);
  File scriptFile = SPIFFS.open("/script.json", "r");
  if (!scriptFile) {
    return;
  }
  while (scriptFile.available()) {
    data += (char)scriptFile.read();
  }
  scriptFile.close();
  BaballeSerial::print("Ok", INFO, true);
  BaballeSerial::print("Envoie du script..", INFO, true);
  // data += "}";
  BaballeSerial::print(data, INFO, true);

  server.send(200, "application/json", data);
  BaballeSerial::print("Ok", INFO, true);
}


void BaballeWebserver::run(){
  server.handleClient();
}
