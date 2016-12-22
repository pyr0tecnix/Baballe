/*baballeScript.h
Dernière modification : 10/09/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie ayant pour but de gérer le script

Méthodes
Publiques

- Constructeur : Instanciation de l'objet. Pas utilisé dans notre cas, la classe
est statique

- void store() : Enregistre le script dans l'EEPROM
- void load() : Charge le script stocké en EEPROM
- void run() : Joue le script chargé
*/

#include "baballeScript.h"
BaballeScript::BaballeScript() {}

Etat BaballeScript::_etat = BEGIN;

unsigned int BaballeScript::_script[NB_ETAT][3];

boolean BaballeScript::init() {
  if (!SPIFFS.begin()) {
    BaballeSerial::print("Echec du montage du système de fichier.", ERROR, true);
    return false;
  }
  BaballeSerial::print("Ok", INFO, true);
  return true;
}

void BaballeScript::store(char* jsonScript){
  StaticJsonBuffer<2000> jsonBuffer;

  BaballeSerial::print("Enregistrement du script..", INFO, false);
  JsonObject& _json = jsonBuffer.parseObject(jsonScript);
  if (!_json.success()) {
    BaballeSerial::print("Erreur lors du parse du script.", ERROR, true);
  }
  File scriptFile = SPIFFS.open("/script.json", "w");
  if (!scriptFile) {
    BaballeSerial::print("Echec d'ouverture pour écriture du fichier du script.", ERROR, true);
  }
  _json.printTo(scriptFile);
  scriptFile.close();
  BaballeSerial::print("Ok", INFO, true);
}

unsigned int BaballeScript::load(){
  StaticJsonBuffer<2000> jsonBuffer;
  BaballeSerial::print("Récupération du script..", INFO, true);

  File scriptFile = SPIFFS.open("/script.json", "r");
  if (!scriptFile) {
    BaballeSerial::print("Echec d'ouverture pour lecture du fichier script.", ERROR, true);
  }

  size_t size = scriptFile.size();

  std::unique_ptr<char[]> buf(new char[size]);
  scriptFile.readBytes(buf.get(), size);

  scriptFile.close();
  JsonObject& _json = jsonBuffer.parseObject(buf.get());
  _json.printTo(Serial);
  if (!_json.success()) {
    BaballeSerial::print("Erreur lors du parse du fichier de script.", ERROR, true);
  }
  BaballeSerial::print("Ok", INFO, true);

  /*Remplissage du script*/
  unsigned int nbEtats = (unsigned int)_json["bsn"];
  // _script = new unsigned int*[nbEtats];
  for(unsigned int i = 0; i < nbEtats; i++) {
    _script[i][0] = (unsigned int)_json["etats"][String(i)][0];
    _script[i][1] = (unsigned int)_json["etats"][String(i)][1];
    _script[i][2] = (unsigned int)_json["etats"][String(i)][2];
  }
  return nbEtats;
}



void BaballeScript::run(){
  BaballeSerial::print("", INFO, true);
  BaballeSerial::print("Lancement de la machine à état", INFO, true);
  /*Chargement du script*/
  unsigned int nombre_etat = load();
  bool exit = false;

  /*Permet de détecter le premier appui sur le bouton, dans ce cas on lance
  le premier état directement car le premier appui a été détecté dans la boucle
  principale.
  Sinon on attends le premier appui dans le script.
  */
  bool _firstPush = true;
  unsigned int cpt_etat = 0;
  String id = "";
  BaballeScript::_etat = BEGIN;

  while(!exit) {
    switch(BaballeScript::_etat) {
      case BEGIN :
      cpt_etat = 0;
      id = "";
      BaballeSerial::print("", INFO, true);
      BaballeSerial::print("Lancement du script : ", INFO, false);
      BaballeSerial::print(nombre_etat, INFO, false);
      BaballeSerial::print(" états.", INFO, true);
      BaballeLED::setCouleur(OFF);

      /*On désactive le Wifi pour économiser la batterie*/
      BaballeWIFI::off();

      /*On active les interruptions*/
      BaballeButton::initInterrupt();
      if(!_firstPush) {
        while(!BaballeButton::getState()){
          yield();
        }
        _firstPush = true;
      }
      BaballeButton::setState(false);
      BaballeScript::_etat = EXEC;
      break;
      case EXEC :
      for(cpt_etat = 0; cpt_etat < nombre_etat; cpt_etat++) {
        id = String(cpt_etat);
        BaballeSerial::print("Etat : ", DEBUG, false);
        BaballeSerial::print(cpt_etat, DEBUG, true);
        /*Application du délai*/
        delay(_script[cpt_etat][0]);
        BaballeLED::fade(_script[cpt_etat][2], _script[cpt_etat][1]);
        /*On remet le flag à zéro pour inhiber les appuis sur le bouton pendant l'état précédent*/
        BaballeButton::setState(false);
        /*Attente de l'autorisation de passer à l'état suivant*/
        while(!BaballeButton::getState()){
          yield();
        }
        BaballeButton::setState(false);
      }
      (!exit) ? BaballeScript::_etat = END : BaballeScript::_etat = BEGIN;
      break;
      case END :
      BaballeSerial::print("Fin du script", DEBUG, true);
      BaballeLED::setCouleur(OFF);
      exit = true;
      break;
    }
  }
}
