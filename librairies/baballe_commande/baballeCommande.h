/*baballeCommande.h
Dernière modification : 15/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie ayant pour but de contenir les fonctions propres à la gestion de l'ESP
et des utilitaires
Méthodes
  Publiques

    - Constructeur : Instanciation de l'objet. Pas utilisé dans notre cas, la classe
      est statique
    - void reboot() : Reboot l'ESP après avoir attendu 1s
    - String IPAddressToString(IPAddress ip) : Convertit une adresse IP en String
    - String MACAddressToString(byte* mac) : Convertit un byte* en String

TODO : Ajouter les commandes de mise en veille et de gestion des interruptions
*/

#ifndef baballeCommande
#define baballeCommande

#include <Ethernet.h>

class BaballeCommande {

  public:

    /*Constructeur*/
    BaballeCommande();

    static void reboot();
    static String IPAddressToString(IPAddress ip);
    static String MACAddressToString(byte* mac);

};
#endif
