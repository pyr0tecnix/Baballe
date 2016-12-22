/*baballeLED.cpp
Dernière modification : 15/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie ayant pour but de gérer la LED de la balle

Méthodes
Publiques

- Constructeur : Instanciation de l'objet. Pas utilisé dans notre cas, la classe
est statique
- void init() : Initialise les sorties utilisées pour la LED et sélectionne la couleur OFF
- void setCouleur(unsigned int r, unsigned int v, unsigned int b) : Fixe la couleur de la LED avec les valeurs rvb
- void setCouleur(unsigned int couleur) : Fixe la couleur de la diode de
à couleur. La couleur est définie par une énumération (OFF, WHITE, RED, GREEN, BLUE, CYAN, PINK, PURPLE, YELLOW, ORANGE)
- unsigned int* getRGBValue(unsigned int _c) : Renvoie un tableau de int contenant les valeurs RGB de la couleur color

Attributs
Publiques

- enum Couleur : Enumération contenant les différentes couleurs de la LED
- static Couleur couleur : Couleur actuelle de la LED
*/

#ifndef baballeLED
#define baballeLED

#include <SPI.h>

#define RED_PIN 12
#define GREEN_PIN 14
#define BLUE_PIN 16

enum Couleur {
  OFF,
  RED,
  GREEN,
  BLUE,
  YELLOW,
  CYAN,
  PINK,
  WHITE,
  PURPLE,
  ORANGE
};

class BaballeLED {

public:
  /*Constructeur*/
  BaballeLED();

  static void init();
  static void setCouleur(unsigned int couleur);
  static void setCouleur(unsigned int r, unsigned int v, unsigned int b);
  static void fade(unsigned int couleur, unsigned int tempo);

  static unsigned int* getRGBValue(unsigned int _c);

private :
  static int calculateStep(unsigned int prevValue, unsigned int endValue);
  static int calculateVal(int step, int val, int i);

  static Couleur _couleur;

};
#endif
