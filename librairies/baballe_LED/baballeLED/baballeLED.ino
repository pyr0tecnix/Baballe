#include <SPI.h>
#include <baballeSerial.h>
#include <baballeLED.h>

BaballeSerial s = BaballeSerial();
BaballeLED s_LED = BaballeLED();

void setup() {

  s.begin(115200);
  s.setVerboseLevel(DEBUG);
  s_LED.init();

  s_LED.setCouleur(RED);
  delay(1000);
  s_LED.setCouleur(GREEN);
  delay(1000);
  s_LED.setCouleur(BLUE);
  delay(1000);
}


void loop() {
}
