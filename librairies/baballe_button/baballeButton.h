/*baballeButton.h
Dernière modification : 15/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie ayant pour but de gérer le bouton poussoir.

Méthodes
  Publiques

    - Constructeur : Instanciation de l'objet. Pas utilisé dans notre cas, la classe
      est statique
*/

#ifndef baballeButton
#define baballeButton

#include <SPI.h>


class BaballeButton {

  public:

    /*Constructeur*/
    BaballeButton();
    static void init();
    static void run();
    static boolean getState();
    static void setState(boolean state);
    static void initInterrupt();
    static void interrupt();

  private:
    static const unsigned int _pinButton;
    static boolean _state;
};
#endif
