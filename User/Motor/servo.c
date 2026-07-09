// @551
#include "servo.h"

void init_servo(SERVO *servo, uint8_t which, float max_angle) {
  servo->which = which;
  servo->angle = 0;
  servo->max_angle = max_angle;
}

void driver_servo(SERVO *servo) {
  (void)servo;
}
