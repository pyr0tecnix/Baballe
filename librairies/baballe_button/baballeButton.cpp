/*baballeButton.cpp
Dernière modification : 15/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie ayant pour but de gérer le bouton poussoir.

Méthodes
  Publiques

    - Constructeur : Instanciation de l'objet. Pas utilisé dans notre cas, la classe
      est statique
*/

#include "baballeButton.h"

BaballeButton::BaballeButton() {}

/*Initialisation du pin utilisé par le bouton*/
const unsigned int BaballeButton::_pinButton = 13;
/*Initialisation de l'état du bouton*/
boolean BaballeButton::_state = false;

void BaballeButton::init() {
  pinMode(_pinButton, INPUT_PULLUP);
}

void BaballeButton::initInterrupt() {
  attachInterrupt(_pinButton, BaballeButton::interrupt, FALLING);
}

void BaballeButton::interrupt(){
  _state = true;
}

void BaballeButton::run() {
  /*Appelle les fonctions en background*/
  yield();
  if(digitalRead(_pinButton) == 0) {
    _state = true;
    delay(100);
  }
}

void BaballeButton::setState(boolean state) {_state = state;}
boolean BaballeButton::getState(){return _state;}
