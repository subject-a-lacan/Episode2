#include "wheel.h"

void init_wheel(WHEEL *wheel, uint8_t which, int8_t dir) {
  wheel->which = which;
  wheel->dir = dir;
  wheel->trust = 0;
  wheel->cur_speed = 0;
  wheel->tar_speed = 0;
  wheel->wheel_pid = init_pid(0, 0, 0, 1, 0, 0);
}

int16_t get_wheel_speed(WHEEL *wheel) {
  (void)wheel;
  return 0;
}

void driver_wheel(WHEEL *wheel) {
  (void)wheel;
}

void set_wheel_dir(WHEEL *wheel, int16_t trust) {
  (void)wheel;
  (void)trust;
}

void set_wheel_ff_param(float offset, float k, float min_pwm) {
  (void)offset;
  (void)k;
  (void)min_pwm;
}

void set_wheel_ff_param_by_which(uint8_t which, float offset, float k, float min_pwm) {
  (void)which;
  (void)offset;
  (void)k;
  (void)min_pwm;
}

void set_wheel_ff_offset_by_which(uint8_t which, float offset) {
  (void)which;
  (void)offset;
}

void set_wheel_ff_k_by_which(uint8_t which, float k) {
  (void)which;
  (void)k;
}

void set_wheel_ff_min_by_which(uint8_t which, float min_pwm) {
  (void)which;
  (void)min_pwm;
}
