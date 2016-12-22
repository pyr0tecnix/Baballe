/*baballeScript.h
Dernière modification : 10/09/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie ayant pour but de gérer la scripturation

Méthodes
  Publiques

    - Constructeur : Instanciation de l'objet. Pas utilisé dans notre cas, la classe
      est statique

      - void store() : Enregistre le script dans l'EEPROM
      - void load() : Charge le script stocké en EEPROM
      - void run() : Joue le script chargé

Attributs
  Privé

*/

#ifndef baballeScript
#define baballeScript
#include <Ethernet.h>
#include <String.h>
#include <baballeSerial.h>
#include <baballeCommande.h>
#include <baballeLED.h>
#include <ArduinoJson.h>
#include <baballeButton.h>
#include <baballeWIFI.h>

#include "FS.h"

#define NB_ETAT 100

enum Etat {
  BEGIN,
  EXEC,
  END
  };


class BaballeScript {

  public:
    BaballeScript();

    static boolean init();
    static void store(char* jsonScript);
    static unsigned int load();
    static void run();

  private:
    static Etat _etat;
    static unsigned int _script[NB_ETAT][3];
};
#endif
