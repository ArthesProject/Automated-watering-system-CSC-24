// Desk simulation of AutoWatering.ino on a PC (not on the Arduino board).
// Arduino functions are replaced by the stubs in Arduino.h and SoftwareSerial.h.
// Build and run from this folder:
//   g++ -std=c++17 -I. desk_simulation.cpp -o sim && ./sim
#include "Arduino.h"
#include "../AutoWatering/AutoWatering.ino"

int main() {
  setup();
  analogv[A0] = 720; analogv[A1] = 600; now_ms = 500; loop();
  printf("T-02 dry soil 720:      pump=%d relay=%d\n", pumpOn, pinstate[6]);
  now_ms = 1000; loop();
  analogv[A0] = 350; now_ms = 1500; loop();
  printf("T-03 wet soil 350:      pump=%d relay=%d\n", pumpOn, pinstate[6]);
  bt.in = "M\r\nP1\n"; now_ms = 1600; loop();
  printf("T-07 M then P1:         auto=%d pump=%d\n", autoMode, pumpOn);
  bt.in = "P0"; now_ms = 1700; loop(); now_ms = 1850; loop();
  printf("T-07 P0 (no newline):   pump=%d\n", pumpOn);
  bt.in = "A\n"; analogv[A0] = 720; now_ms = 2000; loop();
  printf("T-07 A, soil 720:       auto=%d pump=%d\n", autoMode, pumpOn);
  printf("Status lines sent to the app:\n%s", bt.out.c_str());
  return 0;
}
