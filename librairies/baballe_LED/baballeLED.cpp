/*baballeLED.cpp
Dernière modification : 22/11/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie ayant pour but de gérer la diode de la balle

Méthodes
  Publiques

    - Constructeur : Instanciation de l'objet. Pas utilisé dans notre cas, la classe
      est statique
    - void init() : Initialise les sorties utilisées pour les LED et sélectionne la couleur OFF
		- void setCouleur(unsigned int r, unsigned int v, unsigned int b) : Fixe la couleur de la LED avec les valeurs rvb
    - void setCouleur(unsigned int couleur) : Fixe la couleur de la diode de
      à couleur. La couleur est définie par une énumération (OFF, WHITE, RED, GREEN, BLUE, CYAN, PINK, PURPLE, YELLOW, ORANGE)
		- unsigned int* getRGBValue(unsigned int _c) : Renvoie un tableau de int contenant les valeurs RGB de la couleur color
*/


#include "baballeLED.h"


/*Variables globales utilisées pour le fade*/
int prevR = 0;
int prevG = 0;
int prevB = 0;
int redVal = 0;
int grnVal = 0;
int bluVal = 0;

Couleur BaballeLED::_couleur = OFF;
/*Constructeur*/
BaballeLED::BaballeLED() {}

void BaballeLED::init() {
	pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
	setCouleur(OFF);
}

void BaballeLED::setCouleur(unsigned int r, unsigned int v, unsigned int b){
	analogWrite(RED_PIN, r);
	analogWrite(GREEN_PIN, v);
	analogWrite(BLUE_PIN, b);
}

unsigned int* BaballeLED::getRGBValue(unsigned int color) {
	static unsigned int RGB[3];
	switch (color) {
		case OFF :
		RGB[0] = 255;
		RGB[1] = 255;
		RGB[2] = 255;
		break;

		case RED :
		RGB[0] = 0;
		RGB[1] = 255;
		RGB[2] = 255;
		break;

		case GREEN :
		RGB[0] = 255;
		RGB[1] = 0;
		RGB[2] = 255;
		break;

		case BLUE :
		RGB[0] = 255;
		RGB[1] = 255;
		RGB[2] = 0;
		break;

		case YELLOW :
		RGB[0] = 0;
		RGB[1] = 0;
		RGB[2] = 255;
		break;

		case CYAN :
		RGB[0] = 255;
		RGB[1] = 0;
		RGB[2] = 0;
		break;

		case PINK :
		RGB[0] = 0;
		RGB[1] = 255;
		RGB[2] = 0;
		break;

		case WHITE :
		RGB[0] = 0;
		RGB[1] = 0;
		RGB[2] = 0;
		break;

		case PURPLE :
		RGB[0] = 0;
		RGB[1] = 255;
		RGB[2] = 127;
		break;

		case ORANGE :
		RGB[0] = 0;
		RGB[1] = 38;
		RGB[2] = 255;
		break;
		}
	return RGB;
}

void BaballeLED::setCouleur(unsigned int couleur) {
	switch (couleur) {
		case OFF :
		analogWrite(RED_PIN, 255);
		analogWrite(GREEN_PIN, 255);
		analogWrite(BLUE_PIN, 255);
		_couleur = OFF;
		break;

		case RED :
		analogWrite(RED_PIN, 0);
		analogWrite(GREEN_PIN, 255);
		analogWrite(BLUE_PIN, 255);
		_couleur = RED;
		break;

		case GREEN :
		analogWrite(RED_PIN, 255);
		analogWrite(GREEN_PIN, 0);
		analogWrite(BLUE_PIN, 255);
		_couleur = GREEN;
		break;

		case BLUE :
		analogWrite(RED_PIN, 255);
		analogWrite(GREEN_PIN, 255);
		analogWrite(BLUE_PIN, 0);
		_couleur = BLUE;
		break;

		case YELLOW :
		analogWrite(RED_PIN, 0);
		analogWrite(GREEN_PIN, 0);
		analogWrite(BLUE_PIN, 255);
		_couleur = YELLOW;
		break;

		case CYAN :
		analogWrite(RED_PIN, 255);
		analogWrite(GREEN_PIN, 0);
		analogWrite(BLUE_PIN, 0);
		_couleur = CYAN;
		break;

		case PINK :
		analogWrite(RED_PIN, 0);
		analogWrite(GREEN_PIN, 255);
		analogWrite(BLUE_PIN, 0);
		_couleur = PINK;
		break;

		case WHITE :
		analogWrite(RED_PIN, 0);
		analogWrite(GREEN_PIN, 0);
		analogWrite(BLUE_PIN, 0);
		_couleur = WHITE;
		break;

		case PURPLE :
		analogWrite(RED_PIN, 0);
		analogWrite(GREEN_PIN, 255);
		analogWrite(BLUE_PIN, 127);
		_couleur = PURPLE;
		break;


		case ORANGE :
		analogWrite(RED_PIN, 0);
		analogWrite(GREEN_PIN, 38);
		analogWrite(BLUE_PIN, 255);
		_couleur = ORANGE;
		break;
	}
}


/*------------------------ Gestion du Fade ----------------------------------*/

int BaballeLED::calculateStep(unsigned int prevValue, unsigned int endValue) {
  int step = endValue - prevValue; // What's the overall gap?
  if (step) {                      // If its non-zero,
    step = 255 / step;            //   divide by 1020
  }
  return step;
}

int BaballeLED::calculateVal(int step, int val, int i) {
  if ((step) && i % step == 0) { // If step is non-zero and its time to change a value,
    if (step > 0) {              //   increment the value if step is positive...
      val += 1;
    }
    else {         //   ...or decrement it if step is negative
      val -= 1;
    }
  }
  // Defensive driving: make sure val stays in the range 0-255
  if (val > 255) {
    val = 255;
  }
  else if (val < 0) {
    val = 0;
  }
  return val;
}


void BaballeLED::fade(unsigned int couleur, unsigned int tempo){
  unsigned int* _rgb = BaballeLED::getRGBValue(couleur);
  int stepR = calculateStep(prevR, _rgb[0]);
  int stepG = calculateStep(prevG, _rgb[1]);
  int stepB = calculateStep(prevB, _rgb[2]);
  int pause = tempo / 255;

  for (int i = 0; i <= 255; i++) {
		yield();
    redVal = calculateVal(stepR, redVal, i);
    grnVal = calculateVal(stepG, grnVal, i);
    bluVal = calculateVal(stepB, bluVal, i);
    BaballeLED::setCouleur(redVal, grnVal, bluVal);
    delay(pause); // Pause for 'wait' milliseconds before resuming the loop
		yield();
  }
  // Update current values for next loop
  prevR = redVal;
  prevG = grnVal;
  prevB = bluVal;
}
