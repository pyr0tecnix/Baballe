#include <SPI.h>

#include <baballeButton.h>
BaballeButton bouton = BaballeButton();

void setup() {
  bouton.init();
  Serial.begin(115200);
  Serial.println("Debut du test du bouton");
}


void loop() {
  bouton.run();
  if (bouton.getState() == true) {
    Serial.println("Appui !");
    bouton.setState(false);
  }
}
