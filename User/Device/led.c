#include "led.h"

void init_LED(LED *led, uint8_t which, uint8_t High_level_is_on) {
  led->which = which;
  led->High_level_is_on = High_level_is_on;
  led->on = 0;
}

void driver_LED(LED *led) {
  (void)led;
}
