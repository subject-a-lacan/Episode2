#include "buzzer.h"

void init_BUZZER(BUZZER *buzzer, uint8_t which, uint8_t High_level_is_on) {
  buzzer->which = which;
  buzzer->High_level_is_on = High_level_is_on;
  buzzer->on = 0;
  buzzer->off_time = 0;
}

void driver_BUZZER(BUZZER *buzzer) {
  (void)buzzer;
}
