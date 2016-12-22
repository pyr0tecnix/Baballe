/*
baballeWIFI.h
Dernière modification : 06/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie contenant les fonctions relatives au Wifi


Méthodes
  Publiques

  - Constructeur : Non utilisé, la classe est statique

*/

#ifndef baballeWIFI
#define baballeWIFI

/*Librairie qui gère le WiFi*/
#include <ESP8266WiFi.h>

class BaballeWIFI
{
  public :
    /*Constructeur*/
    BaballeWIFI();
    static void init(char* ssid, char* password);
    static void off();

};

#endif
