#include <SPI.h>
#include <Ethernet.h>

#include <baballeSerial.h>
#include <baballeScript.h>
#include <baballeCommande.h>
#include <baballeLED.h>
#include <baballeButton.h>
#include <baballeWIFI.h>

BaballeSerial s = BaballeSerial();
BaballeLED s_LED = BaballeLED();
BaballeScript s_Script = BaballeScript();
BaballeButton bouton = BaballeButton();

void setup() {

  s.begin(115200);
  s.setVerboseLevel(DEBUG);

  char json[] = "{\"date_fichier_config\":\"Wed Oct 12 2016\",\"baballe_state_number\":\"8\",\"etats\":{\"0\":{\"baballe_state_id\":\"1\",\"baballe_state_delay\":\"300\",\"baballe_state_time\":\"500\",\"baballe_state_color\":1},\"1\":{\"baballe_state_id\":\"2\",\"baballe_state_delay\":\"1000\",\"baballe_state_time\":\"2000\",\"baballe_state_color\":2},\"2\":{\"baballe_state_id\":\"3\",\"baballe_state_delay\":\"0\",\"baballe_state_time\":\"2000\",\"baballe_state_color\":3},\"3\":{\"baballe_state_id\":\"4\",\"baballe_state_delay\":\"0\",\"baballe_state_time\":\"2000\",\"baballe_state_color\":4},\"4\":{\"baballe_state_id\":\"5\",\"baballe_state_delay\":\"0\",\"baballe_state_time\":\"4000\",\"baballe_state_color\":5},\"5\":{\"baballe_state_id\":\"6\",\"baballe_state_delay\":\"1000\",\"baballe_state_time\":\"500\",\"baballe_state_color\":6},\"6\":{\"baballe_state_id\":\"7\",\"baballe_state_delay\":\"100\",\"baballe_state_time\":\"300\",\"baballe_state_color\":9},\"7\":{\"baballe_state_id\":\"8\",\"baballe_state_delay\":\"0\",\"baballe_state_time\":\"2000\",\"baballe_state_color\":8}}}";
  s_LED.init();
  bouton.init();
  s_Script.init();
  s_Script.run();
}


void loop() {
}
