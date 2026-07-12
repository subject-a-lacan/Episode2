#include "buzzer.h"
#include "ti_msp_dl_config.h"

void driver_BUZZER(BUZZER *buzzer) {
  if (buzzer->which == 1) {
    if (1 ^ ((bool)(buzzer->on) ^ (bool)(buzzer->High_level_is_on))) {
      DL_GPIO_setPins(BUZZER_PORT, BUZZER_PIN_BUZZER_PIN);
    } else {
      DL_GPIO_clearPins(BUZZER_PORT, BUZZER_PIN_BUZZER_PIN);
    }
  }

  return;
}

void init_BUZZER(BUZZER *buzzer, uint8_t which, uint8_t High_level_is_on) {
  buzzer->High_level_is_on = High_level_is_on;
  buzzer->on = 0;
  buzzer->which = which;
  buzzer->off_time = 0;

  return;
}
