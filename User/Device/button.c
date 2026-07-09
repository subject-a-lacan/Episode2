#include "button.h"

void init_button(BUTTON *button, uint8_t which, uint8_t Press_is_high_level) {
  button->which = which;
  button->Press_is_high_level = Press_is_high_level;
  button->last = 0;
  button->now = 0;
  button->long_press_cnt = 0;
  button->long_triggered = 0;
}

void driver_button(BUTTON *button) {
  (void)button;
}

void server_button(BUTTON *button, BUTTON_STATION station) {
  (void)button;
  (void)station;
}
