#include <SPI.h>
#include <baballe.h>


Baballe _baballe = Baballe();
void setup() {
  _baballe.init();
}

void loop() {
  _baballe.run();
}
